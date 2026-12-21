#!/usr/bin/env python3
"""Small, in-memory WebRTC signaling service for the rollback player."""

import argparse
import base64
import json
import re
import secrets
import time
from dataclasses import dataclass, field
from http.server import BaseHTTPRequestHandler, HTTPServer
from pathlib import Path

PROTOCOL = "mssb-rollback-v2"
MAX_BODY = 48 * 1024
ROOM_ALPHABET = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789"
FIELDS = {
    "queue": set(), "create": set(), "join": {"room"},
    "poll": {"token"}, "leave": {"token"},
    "signal": {"token", "generation", "code"}, "restart": {"token", "generation"},
}


class Rejected(ValueError):
    def __init__(self, status=400):
        self.status = status


def validate_ice(servers):
    if not isinstance(servers, list) or len(servers) > 8 or len(json.dumps(servers)) > 4096:
        raise ValueError("Expected up to eight ICE servers (4 KiB total)")
    for server in servers:
        if (not isinstance(server, dict) or set(server) - {"urls", "username", "credential"}
                or not all(isinstance(v, str) for v in server.values())
                or not re.fullmatch(r"(?:stun|turn|turns):[^\s/@]+", server.get("urls", ""))):
            raise ValueError("Expected a single STUN or TURN URL per ICE entry")
    return servers


def validate_signal(code, port):
    kind = "offer" if port == 0 else "answer"
    prefix = f"{PROTOCOL}.{kind}."
    if not isinstance(code, str) or len(code) > 32768 or not code.startswith(prefix):
        raise Rejected()
    try:
        sdp = base64.b64decode(code[len(prefix):], validate=True).decode("ascii")
    except ValueError:
        raise Rejected() from None
    media = [line for line in sdp.splitlines() if line.startswith("m=")]
    if (not sdp.startswith("v=0") or "a=candidate:" not in sdp or len(media) != 1
            or not re.fullmatch(r"m=application \d+ UDP/DTLS/SCTP webrtc-datachannel", media[0])):
        raise Rejected()


@dataclass
class Room:
    created: float
    invite: str
    players: list = field(default_factory=list)
    seen: list = field(default_factory=list)
    generation: int = 1
    codes: list = field(default_factory=lambda: [None, None])

    def expired(self, now):
        if len(self.players) == 1:
            return now - self.created >= 120 or now - self.seen[0] >= 15
        return now - min(self.seen) >= 75

    def state(self, port):
        return {"protocol": PROTOCOL, "paired": len(self.players) == 2,
                "generation": self.generation, "code": self.codes[1 - port]}


class Matchmaker:
    """One serialized HTTP event loop owns the rooms. Never persist SDPs or tokens."""

    def __init__(self, ice_servers=(), capacity=128, clock=time.monotonic):
        self.servers = validate_ice(list(ice_servers))
        self.capacity = capacity
        self.clock = clock
        self.rooms = []
        self.tokens = {}

    def expire(self):
        now = self.clock()
        for room in self.rooms.copy():
            if room.expired(now):
                self.drop(room)

    def drop(self, room):
        self.rooms.remove(room)
        for token in room.players:
            del self.tokens[token]

    def enter(self, action, invite):
        if action == "join" and (not isinstance(invite, str) or len(invite) != 10):
            raise Rejected()
        room = None
        if action != "create":
            room = next((r for r in self.rooms if r.invite == invite and len(r.players) == 1), None)
        if not room:
            if action == "join":
                raise Rejected(410)
            if len(self.rooms) >= self.capacity:
                raise Rejected(503)
            if action == "create":
                while True:
                    invite = "".join(secrets.choice(ROOM_ALPHABET) for _ in range(10))
                    if all(r.invite != invite for r in self.rooms):
                        break
            room = Room(self.clock(), invite)
            self.rooms.append(room)
        port = len(room.players)
        token = secrets.token_urlsafe(24)
        while token in self.tokens:
            token = secrets.token_urlsafe(24)
        self.tokens[token] = (room, port)
        room.players.append(token)
        room.seen.append(self.clock())
        return dict(room.state(port), token=token, room=room.invite, port=port, iceServers=self.servers)

    def handle(self, request):
        self.expire()
        if not isinstance(request, dict) or request.get("protocol") != PROTOCOL:
            raise Rejected(409)
        action = request.get("action")
        if (not isinstance(action, str) or action not in FIELDS
                or set(request) != FIELDS[action] | {"action", "protocol"}):
            raise Rejected()
        if action in ("create", "join", "queue"):
            return self.enter(action, request.get("room", ""))

        token = request["token"]
        if not isinstance(token, str) or token not in self.tokens:
            raise Rejected(410)
        room, port = self.tokens[token]
        if action == "leave":
            self.drop(room)
            return {"protocol": PROTOCOL}
        if action in ("signal", "restart"):
            generation = request["generation"]
            if type(generation) is not int or generation < 1 or generation > room.generation or len(room.players) < 2:
                raise Rejected()
            # Retried requests for a completed exchange cannot overwrite a new one.
            if generation == room.generation:
                if action == "restart":
                    if not all(room.codes):
                        raise Rejected(409)
                    room.generation += 1
                    room.codes = [None, None]
                else:
                    code = request["code"]
                    validate_signal(code, port)
                    if (port == 1 and not room.codes[0]) or room.codes[port] not in (None, code):
                        raise Rejected(409)
                    room.codes[port] = code
        room.seen[port] = self.clock()
        return room.state(port)


class Handler(BaseHTTPRequestHandler):
    def setup(self):
        self.request.settimeout(3)
        super().setup()

    def do_POST(self):
        try:
            if self.path != "/match":
                raise Rejected(404)
            sizes = self.headers.get_all("Content-Length", [])
            if (len(sizes) != 1 or "Transfer-Encoding" in self.headers or "X-Player-Key" in self.headers
                    or self.headers.get_content_type() != "application/json"):
                raise Rejected()
            size = int(sizes[0])
            if not 0 < size <= MAX_BODY:
                raise Rejected(413)
            data = self.rfile.read(size)
            if len(data) != size:
                raise Rejected()
            packet = json.loads(data.decode("utf-8"))
            status, result = 200, self.server.matches.handle(packet)
        except Rejected as error:
            status, result = error.status, {"error": "rejected"}
        except (ValueError, RecursionError):
            status, result = 400, {"error": "invalid"}
        body = json.dumps(result, separators=(",", ":")).encode()
        self.send_response(status)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    def log_message(self, fmt, *args):
        pass


class MatchServer(HTTPServer):
    request_queue_size = 64

    def service_actions(self):
        self.matches.expire()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--bind", default="127.0.0.1", help="listen address behind your HTTPS proxy")
    parser.add_argument("--port", type=int, default=18788)
    parser.add_argument("--ice-servers", type=Path, help="JSON array of browser ICE server entries")
    args = parser.parse_args()
    if not 0 <= args.port <= 65535:
        parser.error("Expected a port between 0 and 65535")
    try:
        ice = json.loads(args.ice_servers.read_text()) if args.ice_servers else []
        matches = Matchmaker(validate_ice(ice))
        with MatchServer((args.bind, args.port), Handler) as server:
            server.matches = matches
            print(f"Matchmaker listening on {args.bind}:{server.server_port}", flush=True)
            server.serve_forever()
    except (OSError, ValueError) as error:
        parser.error(str(error))
    except KeyboardInterrupt:
        pass


if __name__ == "__main__":
    main()

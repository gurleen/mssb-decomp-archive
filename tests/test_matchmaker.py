import base64
import http.client
import json
import threading
import unittest

from tools.matchmaker import Handler, Matchmaker, MatchServer, PROTOCOL, Rejected, validate_ice


def signal(kind, marker=""):
    data = ("v=0\r\nm=application 9 UDP/DTLS/SCTP webrtc-datachannel\r\n"
            f"a=candidate:test{marker}\r\n")
    return f"{PROTOCOL}.{kind}." + base64.b64encode(data.encode()).decode()


class Matches(unittest.TestCase):
    def setUp(self):
        self.now = 1000
        self.pool = Matchmaker(capacity=2, clock=lambda: self.now)

    def call(self, action, **fields):
        return self.pool.handle(dict(protocol=PROTOCOL, action=action, **fields))

    def reject(self, status, action, **fields):
        with self.assertRaises(Rejected) as error:
            self.call(action, **fields)
        self.assertEqual(error.exception.status, status)

    def test_private_invites_never_enter_public_queue(self):
        private = self.call("create")
        public = self.call("queue")
        self.assertEqual(public["room"], "")
        self.assertFalse(public["paired"])
        self.reject(503, "create")
        self.reject(410, "join", room="XXXXXXXXXX")
        self.reject(400, "join", room="")
        invited = self.call("join", room=private["room"])
        visitor = self.call("queue")
        self.reject(410, "join", room=private["room"])
        players = (private, public, invited, visitor)
        self.assertEqual([p["port"] for p in players], [0, 0, 1, 1])
        self.assertEqual(len({p["token"] for p in players}), 4)
        self.assertTrue(self.call("poll", token=private["token"])["paired"])
        self.assertNotIn("token", self.call("poll", token=invited["token"]))
        self.call("leave", token=invited["token"])
        self.reject(410, "poll", token=private["token"])
        self.assertTrue(self.call("poll", token=public["token"])["paired"])

    def test_signal_direction_retries_and_simultaneous_ice_restart(self):
        p1, p2 = (self.call("queue")["token"] for _ in range(2))
        offer, answer = signal("offer"), signal("answer")
        self.reject(409, "signal", token=p2, generation=1, code=answer)
        self.reject(400, "signal", token=p2, generation=1, code=offer)
        self.reject(400, "signal", token=p1, generation=True, code=offer)
        self.reject(400, "signal", token=p1, generation=2, code=offer)
        self.assertIsNone(self.call("signal", token=p1, generation=1, code=offer)["code"])
        self.call("signal", token=p1, generation=1, code=offer)
        self.reject(409, "signal", token=p1, generation=1, code=signal("offer", "conflict"))
        self.reject(409, "restart", token=p2, generation=1)
        self.assertEqual(self.call("signal", token=p2, generation=1, code=answer)["code"], offer)
        self.assertEqual(self.call("poll", token=p1)["code"], answer)
        for token in (p1, p2):
            state = self.call("restart", token=token, generation=1)
            self.assertEqual(state["generation"], 2)
            self.assertIsNone(state["code"])
        self.call("signal", token=p1, generation=1, code=offer)
        self.assertIsNone(self.call("poll", token=p2)["code"])
        new_offer = signal("offer", "restart")
        self.call("signal", token=p1, generation=2, code=new_offer)
        self.assertEqual(self.call("poll", token=p2)["code"], new_offer)

    def test_expiration_clears_waiting_players_and_inactive_matches(self):
        stale = self.call("queue")
        self.now += 15
        self.assertFalse(self.call("queue")["paired"])
        self.reject(410, "poll", token=stale["token"])
        room = self.call("create")
        for _ in range(11):
            self.now += 10
            self.call("poll", token=room["token"])
        self.now += 10
        self.reject(410, "join", room=room["room"])
        p1, p2 = (self.call("queue")["token"] for _ in range(2))
        for _ in range(5):
            self.now += 60
            for token in (p1, p2):
                self.call("poll", token=token)
        self.now += 60
        self.call("poll", token=p2)
        self.now += 15
        self.pool.expire()
        self.assertEqual(self.pool.tokens, {})
        self.assertEqual(self.pool.rooms, [])

    def test_reject_unexpected_fields_and_non_data_signals(self):
        self.reject(400, "queue", url="private")
        self.reject(400, "queue", key="private")
        self.reject(400, "input", tick=0)
        self.reject(410, "poll", token="not-a-player")
        self.reject(400, "leave", room="AAAAAAAAAA")
        self.reject(400, [], room=None)
        ticket = self.call("queue")
        self.call("queue")
        for code in (None, "x" * 32769, PROTOCOL + ".offer.!", signal("offer", "\r\nm=video 0")):
            self.reject(400, "signal", token=ticket["token"], generation=1, code=code)

    def test_ice_config_is_explicit_and_bounded(self):
        self.assertEqual(self.call("queue")["iceServers"], [])
        servers = [{"urls": "stun:example.invalid:3478"},
                   {"urls": "turns:relay.example.invalid:5349?transport=tcp", "username": "p", "credential": "c"}]
        pool = Matchmaker(servers)
        state = pool.handle({"protocol": PROTOCOL, "action": "queue"})
        self.assertEqual(state["iceServers"], servers)
        for invalid in ({"urls": "http://example.invalid"}, [{"urls": "http://example.invalid"}],
                        servers * 5, [{"urls": "turn:relay.invalid", "credential": "x" * 4096}]):
            with self.assertRaises(ValueError):
                validate_ice(invalid)

    def test_http_accepts_only_bounded_json_without_player_key(self):
        server = MatchServer(("127.0.0.1", 0), Handler)
        self.addCleanup(server.server_close)
        server.matches = self.pool
        worker = threading.Thread(target=server.serve_forever, args=(0.01,))
        worker.start()
        self.addCleanup(worker.join)
        self.addCleanup(server.shutdown)

        def post(data, headers=None):
            conn = http.client.HTTPConnection(*server.server_address, timeout=2)
            try:
                conn.request("POST", "/match", data, headers or {"Content-Type": "application/json"})
                response = conn.getresponse()
                self.assertEqual(response.getheader("Cache-Control"), "no-store")
                return response.status, json.loads(response.read())
            finally:
                conn.close()

        packet = json.dumps({"action": "queue", "protocol": PROTOCOL})
        self.assertEqual(post(packet, {"Content-Type": "application/json", "X-Player-Key": "private"})[0], 400)
        self.assertEqual(post(packet, {"Content-Type": "text/plain"})[0], 400)
        self.assertEqual(post(packet.replace(PROTOCOL, "mssb-rollback-v1"))[0], 409)
        self.assertEqual(post(b"\xff")[0], 400)
        self.assertEqual(post(b"[" * 5000)[0], 400)
        self.assertEqual(post(b"x" * 50000)[0], 413)
        self.assertEqual(post(packet)[0], 200)

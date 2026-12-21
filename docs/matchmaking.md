# Self-hosted matchmaking

The rollback player can pair two people through a service you run. Every player still runs the [local launcher](browser.md) with their own disc and the same rollback build. The service handles pairing, then the browsers exchange gameplay messages over WebRTC. The repository does not provide a hosted service.

## Try it on one computer

Start the service from the repository root. It uses the Python standard library and listens on loopback by default.

```sh
python3 tools/matchmaker.py
```

After building the rollback runtime, run each player in a separate terminal. Use two browser profiles and leave all three terminals running.

```sh
python3 play.py --rollback --port 18787 --matchmaker http://127.0.0.1:18788
```

```sh
python3 play.py --rollback --port 18789 --matchmaker http://127.0.0.1:18788
```

- **Find a public match** pairs the next two people in this service’s queue. The first player gets port one.
- **Create private room** gives player one a 10-character invitation. Send it to player two, who enters it under **Room code** and clicks **Join room**. An invitation admits one guest.
- **Cancel** leaves the queue or closes the room. An unmatched booking expires after two minutes. Try again if the other player leaves.
- **Manual LAN** still works directly between trusted peers. Without `--matchmaker`, only this option appears and the browser contacts no signaling, STUN or TURN service.

When both pages show **Connected**, each player clicks **Play ball**. Follow the [browser instructions](browser.md) to start an Exhibition game.

## Connect over the internet

Run one matchmaker behind an HTTPS reverse proxy and give both players the same service base URL, for example `python3 play.py --rollback --matchmaker https://match.example.org`. Leave the game launcher on each player’s own computer. **Never expose the launcher, its URL, or its private key.**

Forward only `POST /match` to the matchmaker’s loopback port. Allow JSON bodies up to 48 KiB. Use request buffering, timeouts and rate limits at the proxy. Avoid logging bodies or attaching user credentials. The service uses one in-memory process with a maximum of 128 rooms. There is no account system. Anyone who can reach it can queue, request an invitation or retrieve the configured ICE servers. Use a trusted service and limit access to your intended players.

The default ICE server list is empty. For players on different networks, configure a STUN service for address discovery and a TURN service for relaying traffic when a direct route fails. Replace the example addresses and credentials with your own in a local JSON file outside version control.

```json
[
  { "urls": "stun:stun.example.org:3478" },
  {
    "urls": "turns:relay.example.org:5349?transport=tcp",
    "username": "temporary-player",
    "credential": "temporary-credential"
  }
]
```

```sh
python3 tools/matchmaker.py --ice-servers /path/to/ice-servers.json
```

Each entry accepts one URL. The service returns this list to every booking client. Use limited, temporary TURN credentials valid for the planned play session. Keep administrative passwords and TURN signing secrets out of this file. The matchmaker does not run a STUN or TURN server itself.

## Privacy and recovery

The launcher checks the local key on each request and forwards the signaling JSON. The service sees room invitations, player-specific session tokens, protocol versions and WebRTC connection descriptions. The service and the other player can learn your IP address. The client sends neither the disc nor the launcher key to the matchmaker or the other player. The service stores rooms in memory, removes them on leave and expires paired rooms after either browser stops checking in for 75 seconds.

During a temporary disconnect the player keeps the ordered data channel open for up to 30 seconds. A matched pair can exchange a fresh offer and answer through the same service to restart ICE. A healthy direct game can continue through a signaling outage. Manual LAN games rely on the browser recovering the existing connection. If the channel closes, the grace period expires or a state check fails, reload and pair again.

## Test without a disc

```sh
python3 -m unittest discover -s tests -p 'test_matchmaker.py'
node --test tests/browser/peer.mjs
```

The second command uses [Chrome and Playwright](browser.md#repeatable-checks). It starts a temporary loopback service, exercises manual pairing, private rooms and the public queue, and injects a disconnected browser state. Chrome renegotiates ICE and sends another packet on the existing channel. To verify gameplay through a TURN server, use the [live Exhibition test](browser.md#repeatable-checks) with `--relay` and a disc.

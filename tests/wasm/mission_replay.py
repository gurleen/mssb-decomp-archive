"""Compare Challenge Mode code built for wasm32 against the original GYQE01 DOL."""

import base64
import itertools
import json
from pathlib import Path
import struct
import subprocess
from tempfile import TemporaryDirectory

from harness import GameCube, compile_wasm


SOURCES = ("game_defaults", "mission_tables", "save_state", "team_setup", "challenge_missions", "sub")
UPDATES = ("ChallengeAwardRecruits", "starMissionRelated2", "ChallengeUpdateShownMissions")
COUNTS = ("ChallengeCountOwned", "ChallengeCountActive", "ChallengeOpponentStatBonus")
BY_CHARACTER = ("ChallengeCharOwned", "StarMissionCountDone", "ChallengeCharPendingStarLevel",
                "ChallengeCharStarLevel", "ChallengeCharStatBonus")
GLOBALS = ("starMissionCompletionTracker", "g_d_GameSettings", "gGameSetup", "lbl_801094E4")


def encode(state):
    return base64.b64encode(state).decode("ascii")


def scenario(game, level, team, seed):
    """Vary the opponent, eligibility flags, recruitment and mission statuses."""
    addr = game.address
    cpu = game.cpu
    captains = cpu.mem_read(addr["lbl_803CB8F0"], 6)
    scouts = cpu.mem_read(addr["lbl_801094E4"], 54 * 28)
    opponent = (team + 1 + seed % 5) % 6
    rival = 19 if seed & 1 else captains[opponent]
    captain = 9 if seed & 2 else rival
    mode = 0 if seed == 15 else 5
    cpu.mem_write(addr["g_d_GameSettings"] + 7, bytes([mode]))
    cpu.mem_write(addr["g_d_GameSettings"] + 0x37, bytes([level]))
    cpu.mem_write(addr["gGameSetup"] + 0x46E4, struct.pack(">I", captain))

    state = bytearray(0x4508)
    state[0x4415] = level
    state[0x441C:0x4420] = bytes([team, captains[team], opponent, rival])
    state[0x4422] = seed % 7
    state[0x44EF:0x44F1] = bytes([seed >> 2 & 1, seed >> 3 & 1])
    for i in range(54):
        slot, row = i * 0x34, i * 28
        flags = scouts[row + 4 + level * 6 + team]
        struct.pack_into(">I", state, slot, addr["lbl_801094E4"] + row)
        state[slot + 4:slot + 6] = scouts[row:row + 2]
        state[slot + 6] = flags if (i + seed) % 3 else 0
        state[slot + 49] = 1 if seed == 14 else (i + seed) % 3
        for j in range(10):
            status = [0, 255, 254, 1, (i + j) % 12][(i * 7 + j * 3 + seed) % 5]
            state[slot + 9 + 2 * j] = status

    ptr = addr["starMissionCompletionTracker"]
    cpu.mem_write(ptr, bytes(state))
    for name in UPDATES:
        game.call(name)
    expected = cpu.mem_read(ptr, len(state))
    counts = [game.call(name, floating=name == "ChallengeOpponentStatBonus") for name in COUNTS]
    values = [[game.call(name, i, floating=name == "ChallengeCharStatBonus") for name in BY_CHARACTER] for i in range(54)]
    stars = [[game.call("challengeStarRelatedInd", i, j) for j in range(10)] for i in range(54)]
    if cpu.mem_read(ptr, len(state)) != expected:
        raise RuntimeError("A PowerPC query changed the mission state")
    return dict(level=level, team=team, seed=seed, mode=mode, captain=captain,
                input=encode(state), expected=encode(expected),
                counts=counts, values=values, stars=stars)


def main():
    with TemporaryDirectory() as tmp:
        work = Path(tmp)
        exports = GLOBALS + UPDATES + COUNTS + BY_CHARACTER + ("challengeStarRelatedInd",)
        module = compile_wasm(work, SOURCES, exports)
        game = GameCube()
        cases = work / "cases.jsonl"
        with cases.open("w") as out:
            print(json.dumps(dict(scouts=game.address["lbl_801094E4"], updates=UPDATES,
                                  counts=COUNTS, functions=BY_CHARACTER)), file=out)
            for args in itertools.product(range(4), range(6), range(16)):
                print(json.dumps(scenario(game, *args)), file=out)
        subprocess.run(["node", Path(__file__).with_suffix(".mjs"), module, cases], check=True)


if __name__ == "__main__":
    main()

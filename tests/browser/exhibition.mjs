// Optional end-to-end test of the local GYQE01 player. Only keyboard events
// drive the game. The diagnostic view of the emulator's memory is read-only.
import assert from 'node:assert/strict';
import { mkdir, mkdtemp, readFile, writeFile } from 'node:fs/promises';
import { fileURLToPath } from 'node:url';
import { parseArgs } from 'node:util';

const help = [
  'node tests/browser/exhibition.mjs --self-test',
  'node tests/browser/exhibition.mjs --server-log build/browser/player.log [--headed] [--rollback] [--relay]',
  'node tests/browser/exhibition.mjs --full-game --server-log HOST_LOG [--guest-server-log GUEST_LOG]',
  '',
  'Start play.py --no-open with stdout redirected to the specified log.',
  'Use --rollback on both commands to test two isolated players and delayed inputs.',
  'Use --full-game with rollback launchers for a one-inning Exhibition in two Chrome processes.',
  'Use --relay with a matchmaker and TURN server to test gameplay after an ICE restart.',
  'The live test uses installed Chrome and a local playwright-core package',
  'in the project or build/browser. It opens a disposable browser profile.',
  'With no arguments, run the offline memory and input checks only.',
].join('\n');

function launcherURL(log) {
  const url = log.split(/\r?\n/).findLast(line => /^http:\/\/127\.0\.0\.1:\d{1,5}\/#[\w-]+$/.test(line));
  if (!url) throw new Error('Missing local player URL');
  return new URL(url);
}

function sample({ buffer, shared }) {
  // gamecube-webgpu src/shared.h and web/shared.js at the revision in play.py.
  // Host counters and DBG_RAM_PTR are little-endian. GameCube RAM is big-endian.
  const host = new DataView(buffer, shared);
  const state = { frames: host.getUint32(196, true) }; // FRAMES_DONE
  const base = host.getUint32(272, true);
  if (!base || base + 0x1800000 > buffer.byteLength) return state;
  const ram = new DataView(buffer, base, 0x1800000);
  const byte = offset => ram.getUint8(offset);
  const half = offset => ram.getUint16(offset);
  const word = offset => ram.getUint32(offset);
  const pointer = offset => {
    const address = word(offset);
    return address >= 0x80000000 && address < 0x81800000 ? address - 0x80000000 : 0;
  };
  if (word(0) !== 0x47595145 || half(4) !== 0x3031) return state; // GYQE01
  const settings = 0xe86fc; // g_d_GameSettings in config/GYQE01/symbols.txt
  state.frame = half(settings + 4);
  state.ports = [byte(settings + 0x50), byte(settings + 0x51)];
  state.exhibition = byte(settings + 6) === 2 && byte(settings + 7) === 0;

  // Follow __OSModuleInfoList instead of assuming a fixed REL address.
  // See src/Dolphin/os/OSLink.c and include/Dolphin/OS/OSModule.h.
  let module = pointer(0x30c8);
  for (let i = 0; i < 12 && module && module + 0x4c <= ram.byteLength; i++) {
    if (word(module) === 2) {
      const menu = pointer(0x3cbbcc); // MenuSceneState and PadLock.active[0]
      if (menu && menu + 4 <= ram.byteLength) state.step = half(menu + 2);
      state.locked = byte(0x3c66b0 + 0x55) === 1;
      // fn_2_14790 in rep_04B0.c sets this when another pad joins.
      if (state.step === 9) state.guestJoined = byte(settings + 0x10) === 1;
      // ModeSelect in selection_state.h. The options dispatcher accepts
      // keyboard input in phase 2 when both PadLock steps are clear.
      if (state.step === 13 && half(0x3c5f04 + 0x30) === 2 && !half(0x3c66b0 + 0x5d)) {
        state.cursor = byte(0x3c5f04 + 0x65);
        state.innings = 2 * byte(0x3c5f04 + 0x3b + 3) + 1;
      }
    }
    if (word(module) === 3) {
      const table = pointer(module + 0x10);
      const index = byte(module + 0x33);
      const section = table + index * 8;
      if (!table || !index || index >= word(module + 12) || section + 8 > ram.byteLength) break;
      const bss = pointer(section);
      if (!bss || word(section + 4) < 0x32888 || bss + 0x32888 > ram.byteLength) break;
      // config/GYQE01/game/symbols.txt gives offsets of g_GameLogic,
      // g_Pitcher and g_Controls. Field offsets come from include/game/
      // UnknownHomes_Game.h and controls.h.
      const logic = bss + 0x318ac;
      state.status = byte(logic + 0x11e);
      state.scene = byte(logic + 0x120);
      state.pitchFrame = half(logic + 0xfc);
      state.pitcher = byte(bss + 0x2f8e0 + 0x13e);
      state.buttons = half(bss + 0x32848 + 4);
      const fielding = word(logic + 8);
      if (fielding < 2) state.fieldingPort = word(logic + 0xec + 4 * fielding);
      state.pitcherX = ram.getFloat32(bss + 0x2f8e0 + 0x8c);
      state.batterX = ram.getFloat32(bss + 0x2f830);
      // g_Scores._04[side][0] holds total runs. fn_3_5D094 in rep_DB8.c
      // awards the game and sets EventTriggers_EndOfGame and winType.
      const scores = bss + 0x317c0;
      state.inning = word(scores);
      state.innings = byte(scores + 0xaa);
      state.bottom = byte(scores + 0xad);
      state.runs = [half(scores + 4), half(scores + 4 + 19 * 2)];
      state.strikes = word(bss + 0x31888);
      state.balls = word(bss + 0x31888 + 4);
      state.outs = word(bss + 0x31888 + 8);
      state.ended = byte(logic + 0x127);
      state.winType = byte(logic + 0x130);
      state.winner = ram.getInt16(scores + 0xa4);
    }
    module = pointer(module + 4);
  }
  return state;
}

function record(events, state) {
  if (!state.exhibition) return;
  if (events.bottom && state.status === 9 && state.ended === 1 && state.winType) {
    events.final ??= state;
  }
  // Exclude attract-mode matches. Require an actual at-bat, an A press and
  // release observed by game code, an airborne pitch and a running simulation.
  if (state.scene !== 1 || state.status !== 1) return;
  events.atBat ??= state;
  if (state.bottom === 1) events.bottom ??= state;
  if (state.buttons & 0x100) events.press ??= state;
  else if (events.press) events.release ??= state;
  if (state.pitcher === 3) events.inAir ??= state;
  const elapsed = (state.frame - events.atBat.frame) & 0xffff;
  if (events.release && events.inAir && elapsed >= 45 && elapsed < 0x8000) events.elapsed ??= elapsed;
}

function observePlayer(read, update) {
  // Listen to the same memory announcement as browser/player.js. Sample on
  // animation frames so even a short button press survives a slow test poll.
  let memory;
  window.Worker = class extends Worker {
    constructor(...args) {
      super(...args);
      this.addEventListener('message', ({ data }) => {
        if (data?.t === 'memory') memory = data;
        if (data?.stats) window.netStats = data.stats;
      });
    }
  };
  const events = {};
  const tick = () => {
    if (memory) {
      const state = read(memory);
      update(events, state);
      // Check that non-silent stereo samples reach a running AudioWorklet.
      // Keep the evidence limited to a boolean, never the contents of the ring.
      if (window.netStats && !events.audio && memory.audio && state.frames % 15 === 0) {
        const ring = new Uint32Array(memory.buffer, memory.audio, 8);
        if (ring[4] && ring[1]) {
          const samples = new Int16Array(memory.buffer, ring[0], ring[1] * 2);
          events.audio = samples.some(sample => sample !== 0);
        }
      }
      window.exhibitionTest = { state, events };
    }
    requestAnimationFrame(tick);
  };
  requestAnimationFrame(tick);
}

// Force a late press at startup and again during the at-bat. Keep subsequent
// packets in order so the reliable channel still behaves like the real one.
function delayPress() {
  const send = RTCDataChannel.prototype.send;
  let first = true,
    last = '0';
  RTCDataChannel.prototype.send = function (message) {
    const packet = JSON.parse(message);
    if (packet.type !== 'input') return send.call(this, message);
    const press = last === '0' && packet.pad !== '0';
    last = packet.pad;
    const atBat = Boolean(window.exhibitionTest?.events.atBat);
    if (!press || (!first && !atBat)) return send.call(this, message);
    if (atBat) window.lateAtBat = { tick: packet.tick, rollbacks: window.netStats.rollbacks };
    first = false;
    const queue = [message];
    this.send = next => queue.push(next);
    setTimeout(
      () => {
        delete this.send;
        if (atBat) RTCDataChannel.prototype.send = send;
        for (const data of queue) send.call(this, data);
      },
      atBat ? 300 : 180
    );
  };
}

async function pair(host, guest) {
  if (await host.locator('#match-create').isVisible()) {
    await host.click('#match-create');
    await host.waitForSelector('#lan-out');
    await guest.fill('#match-room', await host.inputValue('#lan-out'));
    await guest.click('#match-join');
    return;
  }
  await Promise.all([host.click('#lan-host'), guest.click('#lan-join')]);
  for (const [from, to] of [
    [host, guest],
    [guest, host],
  ]) {
    await from.waitForSelector('#lan-out');
    await to.fill('#lan-in', await from.inputValue('#lan-out'));
    await to.click('#lan-apply');
  }
}

function forceRelay() {
  window.RTCPeerConnection = class extends RTCPeerConnection {
    constructor(config) {
      super({ ...config, iceTransportPolicy: 'relay' });
      window.testConnection = this;
    }
    get connectionState() {
      return this.interrupted ? 'disconnected' : super.connectionState;
    }
  };
}

async function testRecovery(players) {
  await Promise.all(players.map(p => p.waitForFunction(() => window.netStats?.verified >= 60)));
  await Promise.all(
    players.map(async page => {
      const candidates = await page.evaluate(async () => {
        const pc = window.testConnection;
        const stats = await pc.getStats();
        const transport = [...stats.values()].find(record => record.type === 'transport');
        const pair = stats.get(transport.selectedCandidatePairId);
        // Hold game traffic while the matchmaker negotiates a new ICE session.
        // Chrome must keep the existing SCTP channel usable through this restart.
        const pending = [];
        const send = RTCDataChannel.prototype.send;
        RTCDataChannel.prototype.send = function (message) {
          pending.push([this, message]);
        };
        const name = () => pc.currentRemoteDescription.sdp.match(/a=ice-ufrag:.*/)[0];
        const initial = name();
        window.restarted = () => name() !== initial;
        window.beforeOutage = window.netStats.tick;
        pc.interrupted = true;
        pc.dispatchEvent(new Event('connectionstatechange'));
        window.resumeGame = () => {
          pc.interrupted = false;
          pc.dispatchEvent(new Event('connectionstatechange'));
          RTCDataChannel.prototype.send = send;
          for (const [channel, message] of pending) send.call(channel, message);
          return pending.length;
        };
        return [pair.localCandidateId, pair.remoteCandidateId].map(id => stats.get(id).candidateType);
      });
      assert.deepEqual(candidates, ['relay', 'relay']);
    })
  );
  await Promise.all(players.map(p => p.waitForFunction(() => window.restarted(), null, { timeout: 24000 })));
  const buffered = await Promise.all(players.map(p => p.evaluate(() => window.resumeGame())));
  assert.ok(buffered.every(count => count > 0));
  await Promise.all(
    players.map(p => p.waitForFunction(() => window.netStats.verified >= window.beforeOutage + 64))
  );
  console.log('Both browsers resumed verified gameplay over TURN after an ICE restart.');
}

function finalScore({ atBat, bottom, final }) {
  assert.equal(atBat.innings, 1);
  assert.equal(atBat.bottom, 0);
  assert.equal(bottom.inning, 1);
  assert.notEqual(bottom.fieldingPort, atBat.fieldingPort);
  assert.ok(final.inning >= 1 && final.inning <= 4);
  assert.equal(final.winner, 1);
  assert.equal(final.winType, 3); // Walk-off, fn_3_5D094.
  assert.deepEqual(final.runs, [0, 1]);
  return { inning: final.inning, runs: final.runs, winner: final.winner, winType: final.winType };
}

async function drive(page, output, guest, fullGame) {
  const limit = Date.now() + (fullGame ? 900_000 : guest ? 240_000 : 180_000);
  const players = guest ? [page, guest] : [page];
  let nextStart = 225;
  let nextA = 0;
  let delayedBat = false;
  let aim;
  let lastCount;
  let last;
  while (Date.now() < limit) {
    const { state, events } = await page.evaluate(() => window.exhibitionTest);
    const phase =
      state.status != null ? 'Game status ' + state.status : 'Menu step ' + (state.step ?? 'loading');
    if (last !== phase) console.log(phase, 'at frame', state.frames);
    last = phase;
    if (fullGame && state.status === 1 && state.scene === 1) {
      const count = [
        state.bottom ? 'Bottom' : 'Top',
        state.inning,
        'of',
        state.innings,
        state.outs,
        'outs',
        state.strikes,
        'strikes',
        state.balls,
        'balls',
        state.runs.join('-'),
      ].join(' ');
      if (count !== lastCount) console.log(count, 'at frame', state.frames);
      lastCount = count;
    }
    if (guest && (await page.locator('#reload').isVisible())) {
      for (const player of [page, guest]) {
        const status = await player.evaluate(() => ({
          verified: window.netStats?.verified,
          rollbacks: window.netStats?.rollbacks,
          mismatch: document.getElementById('notice').innerText.match(/out of sync at field \d+/)?.[0],
        }));
        console.error('Session stopped', status);
      }
      throw new Error('Session stopped');
    }
    const done = events.elapsed && (!fullGame || events.final);
    if (
      done &&
      (!guest ||
        (await guest.evaluate(full => {
          const e = window.exhibitionTest.events;
          return e.elapsed && (!full || !!e.final);
        }, fullGame)))
    ) {
      if (guest) {
        // Require a completed state comparison after both observed the pitch or final score.
        const through =
          Math.max(...(await Promise.all(players.map(p => p.evaluate(() => window.netStats.tick))))) + 15;
        await Promise.all(
          players.map(p => p.waitForFunction(tick => window.netStats.verified >= tick, through))
        );
        events.peers = await Promise.all(
          players.map(p =>
            p.evaluate(() => ({
              ...window.netStats,
              audio: window.exhibitionTest.events.audio,
              lateAtBat: window.lateAtBat,
              ports: window.exhibitionTest.events.atBat.ports,
            }))
          )
        );
        // Keep numerical diagnostics if an assertion fails. Playwright errors
        // themselves are never logged because they can contain the private URL.
        await writeFile(output + '/observed.json', JSON.stringify(events, null, 2) + '\n');
        for (const peer of events.peers) {
          console.log(
            'Verified through',
            peer.verified,
            'fields with',
            peer.rollbacks,
            'rollbacks on ports',
            peer.ports
          );
          assert.deepEqual(peer.ports.slice().sort(), [0, 1]);
          assert.ok(peer.lateAtBat && peer.verified > peer.lateAtBat.tick);
          assert.ok(peer.rollbacks > peer.lateAtBat.rollbacks && peer.replayed >= peer.rollbacks);
          assert.ok(peer.verified <= peer.committed && peer.committed <= peer.tick);
          assert.ok(peer.released > peer.lateAtBat.tick && peer.released <= peer.committed);
          assert.ok(peer.audio, 'Expected audio playback on both players');
        }
        assert.deepEqual(events.peers[0].ports, events.peers[1].ports);
        if (fullGame) {
          // Re-read both scoreboards after the checksum so a transient
          // speculative result cannot pass just because it was seen once.
          const [home, away] = await Promise.all(players.map(p => p.evaluate(() => window.exhibitionTest)));
          events.result = finalScore(home.events);
          events.guestFinal = away.events.final;
          for (const player of [home, away]) {
            assert.deepEqual(finalScore(player.events), events.result);
            assert.deepEqual(finalScore({ ...player.events, final: player.state }), events.result);
          }
          console.log('Both peers completed the Exhibition with the same walk-off score', events.result.runs);
        }
      }
      await page.locator('#screen').screenshot({ path: output + (fullGame ? '/final.png' : '/pitch.png') });
      await writeFile(output + '/evidence.json', JSON.stringify(events, null, 2) + '\n');
      return;
    }
    // Start skips the intro and accepts the title. A accepts the save prompt,
    // default Exhibition teams, both batting orders, stadium and game options.
    if (fullGame && events.final) {
      await page.waitForTimeout(55);
      continue;
    }
    if (state.frames < 1040) {
      if (state.frames >= nextStart) {
        await page.keyboard.press('Enter', { delay: 170 });
        nextStart += 95;
      }
    } else if (guest && state.step === 9 && !state.guestJoined) {
      // With two independent browsers, P1 can otherwise confirm a CPU opponent
      // before P2's first press reaches the unlocked captain selection menu.
      if (Date.now() >= nextA) {
        await guest.keyboard.press('KeyX', { delay: 150 });
        nextA = Date.now() + 350;
      }
    } else if (fullGame && state.step === 13) {
      // Game Options starts on Start Game. Move up twice to Innings,
      // lower it to 1, then use B to return to Start Game.
      if (state.cursor !== undefined && Date.now() >= nextA) {
        const key =
          state.innings === 1 ? (state.cursor ? 'KeyZ' : 'KeyX') : state.cursor === 3 ? 'KeyF' : 'KeyT';
        await page.keyboard.press(key, { delay: 110 });
        nextA = Date.now() + 260;
      }
    } else if (fullGame && events.atBat) {
      // Only the pitcher throws. Keep the batter idle through the cutscenes, too.
      // Throw strikes in the top half and pitch inside in the bottom half.
      const active = state.status === 1 && state.scene === 1;
      const pitcher = players[state.fieldingPort];
      const dir = active && state.bottom ? Math.sign(state.batterX) : 0;
      if (aim && (aim.pitcher !== pitcher || aim.dir !== dir)) {
        await aim.pitcher.keyboard.up(aim.key);
        aim = undefined;
      }
      if (dir && !aim) {
        const key = dir > 0 ? 'ArrowRight' : 'ArrowLeft';
        await pitcher.keyboard.down(key);
        aim = { pitcher, key, dir };
      }
      const ready = !state.bottom || dir * state.pitcherX > 0.39;
      if (active && state.pitcher === 1 && ready && Date.now() >= nextA) {
        // The other browser may still be finishing the previous cutscene.
        // Both delay hooks must be armed before either player presses a key.
        if (!delayedBat) await guest.waitForFunction(() => !!window.exhibitionTest.events.atBat);
        const inputs = [pitcher.keyboard.press('KeyX', { delay: 170 })];
        if (!delayedBat) {
          // Also exercise delayed input from the batter without swinging.
          inputs.push(players[1 - state.fieldingPort].keyboard.press('KeyJ', { delay: 170 }));
          delayedBat = true;
        }
        await Promise.all(inputs);
        nextA = Date.now() + 310;
      }
    } else if (Date.now() >= nextA && !(state.step >= 9 && state.step <= 13 && state.locked)) {
      const playing = state.status != null;
      await Promise.all(players.map(p => p.keyboard.press('KeyX', { delay: playing ? 170 : 150 })));
      nextA = Date.now() + (playing ? 440 : 850);
    }
    await page.waitForTimeout(55);
  }
  throw new Error(fullGame ? 'No completed Exhibition observed' : 'No pitch observed');
}

async function run(log, headed, rollback, fullGame, guestLog, relay) {
  // Never print Playwright errors or URLs. Navigation diagnostics can include
  // the launcher's private fragment. Report only the current test stage.
  let stage = 'reading the local play.py log';
  try {
    const url = launcherURL(await readFile(log, 'utf8'));
    const urls = [url];
    if (rollback) urls.push(guestLog ? launcherURL(await readFile(guestLog, 'utf8')) : url);
    stage = 'loading the optional local playwright-core package';
    const { chromium } = await import('playwright-core').catch(error => {
      if (error.code !== 'ERR_MODULE_NOT_FOUND') throw error;
      return import('../../build/browser/node_modules/playwright-core/index.mjs');
    });
    const root = fileURLToPath(new URL('../../build/browser/', import.meta.url));
    await mkdir(root, { recursive: true });
    const output = await mkdtemp(root + 'exhibition-');
    stage = 'starting installed Chrome';
    const browsers = [];
    try {
      for (const _ of urls) {
        browsers.push(
          await chromium.launch({ channel: 'chrome', headless: !headed, args: ['--mute-audio'] })
        );
      }
      stage = 'opening the local launcher';
      const players = await Promise.all(
        urls.map(async (url, i) => {
          const page = await browsers[i].newPage({ viewport: { width: 1334, height: 860 } });
          await page.addInitScript({ content: '(' + observePlayer + ')(' + sample + ',' + record + ');' });
          if (rollback) await page.addInitScript(delayPress);
          if (relay) await page.addInitScript(forceRelay);
          await page.goto(url.href);
          assert.equal(await page.locator('#lan-pair').count(), rollback ? 1 : 0);
          return page;
        })
      );
      const [page, guest] = players;
      if (guest) {
        stage = 'pairing the two browsers over WebRTC';
        if (relay) assert.ok(await page.locator('#match-create').isVisible());
        await pair(page, guest);
      }
      stage = 'starting the WebGPU player';
      await Promise.all(
        players.map(async p => {
          await p.locator('#play').click();
          await p.waitForFunction(
            () => window.exhibitionTest && !document.getElementById('stop').hidden,
            null,
            { timeout: 90_000 }
          );
        })
      );
      if (relay) {
        stage = 'verifying TURN traffic and resuming gameplay after an ICE restart';
        await testRecovery(players);
      }
      stage = fullGame ? 'playing a one-inning Exhibition' : 'waiting for Exhibition gameplay and a pitch';
      try {
        await Promise.all(players.map(p => p.locator('#screen').focus()));
        await drive(page, output, guest, fullGame);
        stage = 'stopping the game';
      } finally {
        if (await page.locator('#stop').isVisible()) await page.locator('#stop').click({ timeout: 3000 });
        if (guest) await guest.locator('#reload').waitFor({ timeout: 18_000 });
        else {
          await page.waitForFunction(
            () => document.getElementById('status')?.textContent === 'Ready to play',
            null,
            { timeout: 18_000 }
          );
        }
      }
      console.log(
        (fullGame ? 'Exhibition final score' : 'Exhibition pitch and game input') +
          ' verified. Evidence in build/browser/' +
          output.slice(root.length)
      );
    } finally {
      await Promise.all(browsers.map(browser => browser.close()));
    }
  } catch {
    console.error('Exhibition test failed while ' + stage + '.');
    process.exitCode = 1;
  }
}

function selfTest() {
  assert.throws(() => launcherURL('https://example.invalid/'));
  const buffer = new ArrayBuffer(0x1801000);
  const ram = new DataView(buffer, 0x1000);
  new DataView(buffer).setUint32(272, 0x1000, true);
  const read = () => sample({ buffer, shared: 0 });
  assert.deepEqual(read(), { frames: 0 });
  ram.setUint32(0, 0x47595145);
  ram.setUint16(4, 0x3031);
  ram.setUint32(0x30c8, 0x80400000);
  ram.setUint32(0x400000, 2);
  ram.setUint32(0x3cbbcc, 0x800e877c);
  ram.setUint16(0xe877e, 9);
  assert.equal(read().guestJoined, false);
  ram.setUint8(0xe86fc + 0x10, 1);
  assert.equal(read().guestJoined, true);
  ram.setUint16(0xe877e, 11);
  assert.equal(read().step, 11);
  ram.setUint16(0xe877e, 13);
  ram.setUint16(0x3c5f04 + 0x30, 2);
  ram.setUint8(0x3c5f04 + 0x65, 3);
  ram.setUint8(0x3c5f04 + 0x3e, 2);
  assert.equal(read().cursor, 3);
  assert.equal(read().innings, 5);
  ram.setUint8(0x3c66b0 + 0x5e, 1);
  assert.equal(read().cursor, undefined);
  ram.setUint32(0x400000, 3);
  ram.setUint32(0x40000c, 8);
  ram.setUint32(0x400010, 0x80400400);
  ram.setUint8(0x400033, 6);
  ram.setUint32(0x400430, 0x80500000);
  ram.setUint32(0x400434, 0x34000);
  ram.setUint8(0x5318ac + 0x11e, 1);
  ram.setUint8(0x5318ac + 0x120, 1);
  ram.setUint8(0xe86fc + 6, 2);
  const events = {};
  ram.setUint8(0xe86fc + 7, 4); // Demo
  record(events, read());
  assert.deepEqual(events, {});
  ram.setUint8(0xe86fc + 7, 0);
  const scores = 0x5317c0;
  const logic = 0x5318ac;
  ram.setUint32(scores, 1);
  ram.setUint8(scores + 0xaa, 1);
  ram.setUint32(logic + 0xf0, 1);
  ram.setUint16(0x532848 + 4, 0x100);
  record(events, read());
  ram.setUint16(0x532848 + 4, 0);
  ram.setUint16(0xe86fc + 4, 70);
  record(events, read());
  assert.equal(events.elapsed, undefined);
  ram.setUint8(0x52f8e0 + 0x13e, 3);
  record(events, read());
  assert.equal(events.elapsed, 70);
  ram.setUint32(logic + 8, 1);
  ram.setUint8(scores + 0xad, 1);
  record(events, read());
  ram.setUint8(logic + 0x11e, 9);
  ram.setUint8(logic + 0x130, 3);
  ram.setUint16(scores + 0x2a, 1);
  ram.setUint16(scores + 0xa4, 1);
  record(events, read());
  assert.equal(events.final, undefined);
  ram.setUint8(logic + 0x127, 1);
  record(events, read());
  assert.deepEqual(finalScore(events), { inning: 1, runs: [0, 1], winner: 1, winType: 3 });
  assert.throws(() => finalScore({ ...events, final: { ...events.final, runs: [1, 1] } }));
  console.log('Offline Exhibition checks passed. No browser launched.');
}

let values;
try {
  ({ values } = parseArgs({
    options: {
      help: { type: 'boolean', short: 'h' },
      'self-test': { type: 'boolean' },
      'server-log': { type: 'string' },
      'guest-server-log': { type: 'string' },
      'full-game': { type: 'boolean' },
      headed: { type: 'boolean' },
      rollback: { type: 'boolean' },
      relay: { type: 'boolean' },
    },
  }));
} catch {
  // A launcher URL accidentally passed on the command line must stay private.
  console.error(help);
  process.exit(2);
}
const fullGame = values['full-game'];
const rollback = values.rollback || fullGame || values.relay;
if (values.help) console.log(help);
else if (((fullGame || values.relay) && !values['server-log']) || (values['guest-server-log'] && !rollback)) {
  console.error(help);
  process.exitCode = 2;
} else if (values['self-test'] || !values['server-log']) selfTest();
else
  await run(
    values['server-log'],
    values.headed,
    rollback,
    fullGame,
    values['guest-server-log'],
    values.relay
  );

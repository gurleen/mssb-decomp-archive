// Optional end-to-end test of the local GYQE01 player. Only keyboard events
// drive the game. The diagnostic view of the emulator's memory is read-only.
import assert from 'node:assert/strict';
import { mkdir, mkdtemp, readFile, writeFile } from 'node:fs/promises';
import { fileURLToPath } from 'node:url';
import { parseArgs } from 'node:util';

const help = [
  'node tests/browser/exhibition.mjs --self-test',
  'node tests/browser/exhibition.mjs --server-log build/browser/player.log [--headed] [--rollback]',
  '',
  'Start play.py --no-open with stdout redirected to the specified log.',
  'Use --rollback on both commands to test two isolated players and delayed inputs.',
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
    }
    module = pointer(module + 4);
  }
  return state;
}

function record(events, state) {
  // Exclude attract-mode matches. Require an actual at-bat, an A press and
  // release observed by game code, an airborne pitch and a running simulation.
  if (!state.exhibition || state.scene !== 1 || state.status !== 1) return;
  events.atBat ??= state;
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

async function drive(page, output, guest) {
  const limit = Date.now() + (guest ? 240_000 : 180_000);
  let nextStart = 225;
  let nextA = 0;
  let last;
  while (Date.now() < limit) {
    const { state, events } = await page.evaluate(() => window.exhibitionTest);
    const phase =
      state.status != null ? 'Game status ' + state.status : 'Menu step ' + (state.step ?? 'loading');
    if (last !== phase) console.log(phase, 'at frame', state.frames);
    last = phase;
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
    if (events.elapsed && (!guest || (await guest.evaluate(() => window.exhibitionTest.events.elapsed)))) {
      if (guest) {
        // Require one more completed state comparison after both observed the pitch.
        const players = [page, guest];
        const through =
          Math.max(...(await Promise.all(players.map(p => p.evaluate(() => window.netStats.tick))))) + 15;
        await Promise.all(
          players.map(p => p.waitForFunction(tick => window.netStats.verified >= tick, through))
        );
        events.peers = await Promise.all(
          players.map(p =>
            p.evaluate(() => ({
              ...window.netStats,
              lateAtBat: window.lateAtBat,
              ports: window.exhibitionTest.events.atBat.ports,
            }))
          )
        );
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
        }
        assert.deepEqual(events.peers[0].ports, events.peers[1].ports);
      }
      await page.locator('#screen').screenshot({ path: output + '/pitch.png' });
      await writeFile(output + '/evidence.json', JSON.stringify(events, null, 2) + '\n');
      return;
    }
    // Start skips the intro and accepts the title. A accepts the save prompt,
    // default Exhibition teams, both batting orders, stadium and game options.
    if (state.frames < 1040) {
      if (state.frames >= nextStart) {
        await page.keyboard.press('Enter', { delay: 170 });
        nextStart += 95;
      }
    } else if (Date.now() >= nextA && !(state.step >= 9 && state.step <= 13 && state.locked)) {
      const playing = state.status != null;
      const players = guest ? [page, guest] : [page];
      await Promise.all(players.map(p => p.keyboard.press('KeyX', { delay: playing ? 170 : 150 })));
      nextA = Date.now() + (playing ? 440 : 850);
    }
    await page.waitForTimeout(55);
  }
  throw new Error('No pitch observed');
}

async function run(log, headed, rollback) {
  // Never print Playwright errors or URLs. Navigation diagnostics can include
  // the launcher's private fragment. Report only the current test stage.
  let stage = 'reading the local play.py log';
  try {
    const url = launcherURL(await readFile(log, 'utf8'));
    stage = 'loading the optional local playwright-core package';
    const { chromium } = await import('playwright-core').catch(error => {
      if (error.code !== 'ERR_MODULE_NOT_FOUND') throw error;
      return import('../../build/browser/node_modules/playwright-core/index.mjs');
    });
    const root = fileURLToPath(new URL('../../build/browser/', import.meta.url));
    await mkdir(root, { recursive: true });
    const output = await mkdtemp(root + 'exhibition-');
    stage = 'starting installed Chrome';
    const browser = await chromium.launch({ channel: 'chrome', headless: !headed, args: ['--mute-audio'] });
    try {
      stage = 'opening the local launcher';
      const players = await Promise.all(
        Array.from({ length: rollback ? 2 : 1 }, async () => {
          const page = await browser.newPage({ viewport: { width: 1334, height: 860 } });
          await page.addInitScript({ content: '(' + observePlayer + ')(' + sample + ',' + record + ');' });
          if (rollback) await page.addInitScript(delayPress);
          await page.goto(url.href);
          assert.equal(await page.locator('#lan-pair').count(), rollback ? 1 : 0);
          return page;
        })
      );
      const [page, guest] = players;
      if (guest) {
        stage = 'pairing the two browsers over WebRTC';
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
      stage = 'waiting for Exhibition gameplay and a pitch';
      try {
        await page.locator('#screen').focus();
        await drive(page, output, guest);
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
        'Exhibition pitch and game input verified. Evidence in build/browser/' + output.slice(root.length)
      );
    } finally {
      await browser.close();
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
  ram.setUint16(0xe877e, 11);
  assert.equal(read().step, 11);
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
  ram.setUint16(0x532848 + 4, 0x100);
  record(events, read());
  ram.setUint16(0x532848 + 4, 0);
  ram.setUint16(0xe86fc + 4, 70);
  record(events, read());
  assert.equal(events.elapsed, undefined);
  ram.setUint8(0x52f8e0 + 0x13e, 3);
  record(events, read());
  assert.equal(events.elapsed, 70);
  console.log('Offline Exhibition checks passed. No browser launched.');
}

let values;
try {
  ({ values } = parseArgs({
    options: {
      help: { type: 'boolean', short: 'h' },
      'self-test': { type: 'boolean' },
      'server-log': { type: 'string' },
      headed: { type: 'boolean' },
      rollback: { type: 'boolean' },
    },
  }));
} catch {
  // A launcher URL accidentally passed on the command line must stay private.
  console.error(help);
  process.exit(2);
}
if (values.help) console.log(help);
else if (values['self-test'] || !values['server-log']) selfTest();
else await run(values['server-log'], values.headed, values.rollback);

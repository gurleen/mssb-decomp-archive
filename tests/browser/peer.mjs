// Optional live WebRTC test. Run with node --test tests/browser/peer.mjs
// and installed Chrome plus playwright-core in the project or build/browser.
import assert from 'node:assert/strict';
import { spawn } from 'node:child_process';
import { createInterface } from 'node:readline';
import { readFile } from 'node:fs/promises';
import test from 'node:test';

const source = await readFile(new URL('../../browser/peer.js', import.meta.url));
const matching = await readFile(new URL('../../browser/matchmaking.js', import.meta.url));
const playwright = await import('playwright-core').catch(async error => {
  if (error.code !== 'ERR_MODULE_NOT_FOUND') throw error;
  return import('../../build/browser/node_modules/playwright-core/index.mjs').catch(error => {
    if (error.code !== 'ERR_MODULE_NOT_FOUND') throw error;
  });
});

async function openPlayer(browser, port, match) {
  const page = await browser.newPage();
  page.setDefaultTimeout(10000);
  // Isolated origins and no disc server. The RTC channel itself is real.
  await page.route('**/*', async route => {
    const path = new URL(route.request().url()).pathname;
    if (path === '/') {
      const flag = match ? ' data-matchmaking' : '';
      return route.fulfill({
        contentType: 'text/html',
        body: `<html${flag}><aside></aside></html>`,
      });
    }
    if (path === '/matchmaking.js') return route.fulfill({ contentType: 'text/javascript', body: matching });
    if (path === '/match' && match) {
      // Mirror the local launcher boundary. Forward only signaling JSON.
      const request = route.request();
      const body = request.postData();
      assert.equal(request.headers()['x-player-key'], 'private-launcher-key');
      assert.ok(!body.includes('private-launcher-key') && !body.includes('http://'));
      const packet = JSON.parse(body);
      if (packet.code) {
        const sdp = Buffer.from(packet.code.split('.')[2], 'base64').toString();
        assert.ok(!sdp.includes('private-launcher-key') && !sdp.includes('http://'));
      }
      const response = await fetch(match, {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body,
      });
      return route.fulfill({
        status: response.status,
        contentType: 'application/json',
        body: await response.text(),
      });
    }
    if (path === '/peer.js') return route.fulfill({ contentType: 'text/javascript', body: source });
    return route.abort();
  });
  await page.goto(`http://127.0.0.1:${port}/#private-launcher-key`);
  await page.evaluate(async () => {
    const { pairPlayers } = await import('/peer.js');
    window.messages = [];
    window.states = [];
    window.reasons = [];
    // Capture the host channel to test invalid incoming packets independently
    // of the checks in peer.send.
    window.RTCPeerConnection = class extends RTCPeerConnection {
      constructor(...args) {
        super(...args);
        window.pc = this;
      }
      get connectionState() {
        return this.outage ? 'disconnected' : super.connectionState;
      }
      createDataChannel(...args) {
        window.channel = super.createDataChannel(...args);
        window.servers = this.getConfiguration().iceServers;
        return window.channel;
      }
    };
    pairPlayers({
      onReady(peer) {
        window.peer = peer;
        peer.onstatechange = state => states.push(state);
        peer.onmessage = data => messages.push(data);
        peer.send({ hello: peer.port });
      },
      onClose(reason) {
        reasons.push(reason);
      },
    });
  });
  return page;
}

async function transfer(from, to, type) {
  await from.waitForSelector('#lan-out');
  const code = await from.inputValue('#lan-out');
  assert.ok(code.startsWith(`mssb-rollback-v2.${type}.`));
  const sdp = Buffer.from(code.split('.')[2], 'base64').toString();
  assert.ok(!sdp.includes('private-launcher-key') && !sdp.includes('http://'));
  await to.fill('#lan-in', code);
  await to.click('#lan-apply');
}

test(
  'two browsers pair manually, exchange ordered JSON and fail closed on invalid data',
  { skip: !playwright && 'Requires optional playwright-core' },
  async t => {
    const browser = await playwright.chromium.launch({ channel: 'chrome' });
    t.after(() => browser.close());
    const host = await openPlayer(browser, 8101);
    const guest = await openPlayer(browser, 8102);

    await host.click('#lan-host');
    await host.click('#lan-reset');
    await host.click('#lan-host');
    await guest.click('#lan-join');
    for (const code of [
      '?',
      'mssb-rollback-v2.offer.!!!',
      'mssb-rollback-v3.offer.eA==',
      'mssb-rollback-v2.answer.eA==',
      'mssb-rollback-v2.offer.' + btoa('m=video'),
    ]) {
      await guest.fill('#lan-in', code);
      await guest.click('#lan-apply');
      assert.match(await guest.textContent('#lan-status'), /Invalid offer/);
    }
    await transfer(host, guest, 'offer');
    await transfer(guest, host, 'answer');
    for (const [port, page] of [host, guest].entries()) {
      await page.waitForFunction(() => window.messages.length);
      assert.deepEqual(await page.evaluate(() => window.messages), [{ hello: 1 - port }]);
      assert.equal(await page.inputValue('#lan-out'), '');
      assert.equal(await page.inputValue('#lan-in'), '');
    }
    assert.deepEqual(await host.evaluate(() => window.servers), []);
    await host.evaluate(() => {
      for (let tick = 0; tick < 100; tick++) peer.send({ tick });
      // Fewer than 16K characters, but larger than 16 KiB in UTF-8.
      channel.send(JSON.stringify({ pad: 'ä'.repeat(8192) }));
    });
    for (const page of [guest, host]) await page.waitForFunction(() => window.reasons.length);
    assert.deepEqual(
      await guest.evaluate(() => messages.slice(1)),
      Array.from({ length: 100 }, (_, tick) => ({ tick }))
    );
    for (const page of [guest, host]) {
      await page.evaluate(() => peer.close());
      assert.equal(await page.evaluate(() => reasons.length), 1);
    }
  }
);

test(
  'self-hosted public queue and private invitations pair real channels and restart ICE in place',
  { skip: !playwright && 'Requires optional playwright-core', timeout: 45000 },
  async t => {
    const server = spawn('python3', ['-B', 'tools/matchmaker.py', '--port', '0'], {
      cwd: new URL('../../', import.meta.url),
    });
    t.after(() => server.kill());
    const lines = createInterface({ input: server.stdout });
    const { value } = await lines[Symbol.asyncIterator]().next();
    assert.match(value, /^Matchmaker listening on 127\.0\.0\.1:\d+$/);
    const service = 'http://' + value.split(' ').at(-1) + '/match';
    const browser = await playwright.chromium.launch({ channel: 'chrome' });
    t.after(() => browser.close());

    for (const mode of ['private', 'public']) {
      const host = await openPlayer(browser, 8103, service);
      const guest = await openPlayer(browser, 8104, service);
      if (mode === 'private') {
        await host.click('#match-create');
        await host.waitForSelector('#lan-out');
        await guest.fill('#match-room', await host.inputValue('#lan-out'));
        await guest.click('#match-join');
      } else {
        await Promise.all([
          host.waitForResponse(response => response.url().endsWith('/match')),
          host.click('#match-public'),
        ]);
        await guest.click('#match-public');
      }
      for (const [port, page] of [host, guest].entries()) {
        await page.waitForFunction(() => messages.length === 1);
        assert.deepEqual(await page.evaluate(() => messages), [{ hello: 1 - port }]);
      }

      if (mode === 'public') {
        // Inject the disconnected state. Chrome still performs the ICE restart
        // and exchanges new credentials over the actual HTTP service.
        for (const page of [host, guest]) {
          await page.evaluate(() => {
            window.iceName = () => pc.currentRemoteDescription.sdp.match(/a=ice-ufrag:.*/)[0];
            window.initial = iceName();
            window.original = peer;
            pc.outage = true;
            pc.dispatchEvent(new Event('connectionstatechange'));
          });
        }
        for (const page of [host, guest]) {
          await page.waitForFunction(() => iceName() !== initial, null, { timeout: 20000 });
          await page.evaluate(() => {
            pc.outage = false;
            pc.dispatchEvent(new Event('connectionstatechange'));
          });
          await page.waitForFunction(() => states.at(-1) === 'connected');
          assert.deepEqual(await page.evaluate(() => states), ['reconnecting', 'connected']);
          assert.ok(await page.evaluate(() => original === peer));
        }
        await guest.evaluate(() => peer.send({ tick: 42 }));
        await host.waitForFunction(() => messages.at(-1).tick === 42);
      }
      await host.evaluate(() => peer.close());
      await guest.waitForFunction(() => reasons.length === 1);
    }
  }
);

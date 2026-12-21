// Optional live WebRTC test. Run with node --test tests/browser/peer.mjs
// and installed Chrome plus playwright-core in the project or build/browser.
import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import test from 'node:test';

const source = await readFile(new URL('../../browser/peer.js', import.meta.url));
const playwright = await import('playwright-core').catch(async error => {
  if (error.code !== 'ERR_MODULE_NOT_FOUND') throw error;
  return import('../../build/browser/node_modules/playwright-core/index.mjs').catch(error => {
    if (error.code !== 'ERR_MODULE_NOT_FOUND') throw error;
  });
});

async function openPlayer(browser, port) {
  const page = await browser.newPage();
  page.setDefaultTimeout(10000);
  // Isolated origins and no disc server. The RTC channel itself is real.
  await page.route('**/*', route => {
    const path = new URL(route.request().url()).pathname;
    if (path === '/') return route.fulfill({ contentType: 'text/html', body: '<aside></aside>' });
    if (path === '/peer.js') return route.fulfill({ contentType: 'text/javascript', body: source });
    return route.abort();
  });
  await page.goto(`http://127.0.0.1:${port}/#private-launcher-key`);
  await page.evaluate(async () => {
    const { pairPlayers } = await import('/peer.js');
    window.messages = [];
    window.reasons = [];
    // Capture the host channel to test invalid incoming packets independently
    // of the checks in peer.send.
    window.RTCPeerConnection = class extends RTCPeerConnection {
      createDataChannel(...args) {
        window.channel = super.createDataChannel(...args);
        window.servers = this.getConfiguration().iceServers;
        return window.channel;
      }
    };
    pairPlayers({
      onReady(peer) {
        window.peer = peer;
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
  assert.ok(code.startsWith(`mssb-rollback-v1.${type}.`));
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
      'mssb-rollback-v1.offer.!!!',
      'mssb-rollback-v2.offer.eA==',
      'mssb-rollback-v1.answer.eA==',
      'mssb-rollback-v1.offer.' + btoa('m=video'),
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

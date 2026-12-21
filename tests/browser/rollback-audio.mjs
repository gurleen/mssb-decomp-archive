// The audio queue has no Dolphin dependencies. Compile its actual patched header
// with a host compiler to exercise release order without a disc, browser or SDK.
import { execFileSync } from 'node:child_process';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import test from 'node:test';
import { fileURLToPath } from 'node:url';

test('only confirmed stereo PCM and playback settings reach the mixer, once per field', t => {
  const cwd = mkdtempSync(join(tmpdir(), 'mssb-audio-'));
  t.after(() => rmSync(cwd, { recursive: true, force: true }));
  const patch = fileURLToPath(new URL('../../browser/runtime/dolphin.patch', import.meta.url));
  const header = 'Source/Core/AudioCommon/RollbackAudio.h';
  execFileSync('git', ['init', '--quiet'], { cwd });
  execFileSync('git', ['apply', '--include=' + header, patch], { cwd });

  const input = `
#include <cassert>
#include "${header}"

int main()
{
  using Audio = AudioCommon::RollbackAudio;
  Audio audio;
  std::vector<Audio::Field> heard;
  auto begin = [&](unsigned field, unsigned confirmed) {
    return audio.Begin(field, confirmed, [&](const auto& pcm) { heard.push_back(pcm); });
  };
  audio.Current().dma_rate = 3375;
  assert(begin(1, 0));
  audio.Current().dma = {1, 2};
  audio.Current().stream = {3, 4};
  audio.Current().volume.emplace(240, 120);
  assert(begin(2, 1));
  assert(heard.size() == 1 && heard[0].dma_rate == 3375);
  audio.Current().stream_rate = 99;
  audio.Current().dma = {5, 6};

  // Rewind two speculative fields. Neither may leave settings or samples behind.
  assert(begin(1, 1));
  assert(!audio.Current().volume && audio.Current().stream.empty() && audio.Current().dma.empty());
  audio.Current().dma = {7, -8, 9, -10};
  audio.Current().stream = {-11, 12};
  audio.Current().volume.emplace(0, 0);
  assert(begin(2, 1));
  assert(heard.size() == 1 && !audio.Current().stream_rate && audio.Current().dma.empty());
  audio.Current().dma = {13, 14};
  assert(begin(3, 3));
  assert(heard.size() == 3);
  assert(heard[1].dma == std::vector<std::int16_t>({7, -8, 9, -10}));
  assert(heard[1].stream == std::vector<std::int16_t>({-11, 12}));
  assert(heard[1].volume && heard[1].volume->first == 0 && heard[1].volume->second == 0);
  assert(heard[2].dma[0] == 13 && heard[2].stream.empty());
  assert(!begin(2, 2) && !begin(3, 4) && !begin(5, 3));

  // Exercise wraparound, duplicate confirmations and a full prediction window.
  for (unsigned first = 3; first < 803; first += 8)
  {
    for (unsigned tick = first; tick < first + 8; ++tick)
    {
      assert(begin(tick, first));
      assert(audio.Current().dma.empty() && !audio.Current().volume);
      audio.Current().dma = {static_cast<std::int16_t>(tick), 0};
    }
    assert(heard.size() == first);
    assert(begin(first + 8, first + 8));
    assert(heard.size() == first + 8);
    for (unsigned tick = first; tick < first + 8; ++tick)
      assert(heard[tick].dma[0] == tick);
  }
}
`;
  const binary = join(cwd, 'audio-test');
  execFileSync(process.env.CXX || 'c++', ['-std=c++20', '-x', 'c++', '-', '-o', binary], {
    cwd,
    input,
  });
  execFileSync(binary, { cwd });
});

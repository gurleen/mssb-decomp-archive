// Expose the emitter's bit fields using each target's native layout.
#include "../game/minigame_fx.c"

static Emitter3880 effect;
static Particle3880 pool[11];

Emitter3880* setup(int count) {
    effect.particles = pool;
    effect._10 = &effect;
    effect._14 = 0xA;
    effect.count = count;
    return &effect;
}

u32 countWord(void) {
    return (effect._14 << 12) | effect.count;
}

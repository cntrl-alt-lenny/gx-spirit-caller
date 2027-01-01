#include "game/ov002_board.h"
#include "game/ov002_destructors.h"
#include "game/destructor.h"
#include <runtime/sinit.h>

struct Ov002SpriteEffects;

extern void Ov002_ConstructSpriteEffectsStub(struct Ov002SpriteEffects *unused0);
extern void Ov002_DestroySpriteEffectsStub(void *obj);

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

/* Runs when the overlay is loaded: constructs gOv002_SpriteEffects and registers its destructor.
 * src/overlay005/sinit_ov005_021b16e4.c explains the pattern. */
void __sinit_ov002_022ca834(void) {
    Ov002_ConstructSpriteEffectsStub(&gOv002_SpriteEffects);
    __register_global_object(&gOv002_SpriteEffects, Ov002_DestroySpriteEffectsStub, &gOv002_SpriteEffectsDestructor);
}

#pragma section INIT end

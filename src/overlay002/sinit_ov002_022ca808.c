#include "game/ov002_animation.h"
#include "game/ov002_destructors.h"
#include "game/destructor.h"
#include <runtime/sinit.h>

struct Ov002Animation;

extern void Ov002_ConstructDuelEffectsStub(struct Ov002Animation *unused0);
extern void Ov002_DestroyDuelEffectsStub(void *obj);

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

/* Runs when the overlay is loaded: constructs gOv002_DuelEffects and registers its destructor.
 * src/overlay005/sinit_ov005_021b16e4.c explains the pattern. */
void __sinit_ov002_022ca808(void) {
    Ov002_ConstructDuelEffectsStub(&gOv002_DuelEffects);
    __register_global_object(&gOv002_DuelEffects, Ov002_DestroyDuelEffectsStub, &gOv002_DuelEffectsDestructor);
}

#pragma section INIT end

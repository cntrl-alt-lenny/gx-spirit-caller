#include "../game/destructor.h"
struct Ov002Animation;
/* __sinit_ov002_022ca6f8: sibling of src/usa/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void Ov002_ConstructDuelEffectsStub(struct Ov002Animation *unused0);
extern void Ov002_DestroyDuelEffectsStub(void *obj);

extern DestructorNode gOv002_DuelEffectsDestructor;
extern struct Ov002Animation gOv002_DuelEffects;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov002_022ca6f8(void) {
    Ov002_ConstructDuelEffectsStub(&gOv002_DuelEffects);
    __register_global_object(&gOv002_DuelEffects, Ov002_DestroyDuelEffectsStub, &gOv002_DuelEffectsDestructor);
}

#pragma section INIT end

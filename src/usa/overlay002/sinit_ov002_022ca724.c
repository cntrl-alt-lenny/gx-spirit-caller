#include "../game/destructor.h"
struct Ov002SpriteEffects;
/* __sinit_ov002_022ca724: sibling of src/usa/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void Ov002_ConstructSpriteEffectsStub(struct Ov002SpriteEffects *unused0);
extern void Ov002_DestroySpriteEffectsStub(void *obj);

extern DestructorNode gOv002_SpriteEffectsDestructor;
extern struct Ov002SpriteEffects gOv002_SpriteEffects;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov002_022ca724(void) {
    Ov002_ConstructSpriteEffectsStub(&gOv002_SpriteEffects);
    __register_global_object(&gOv002_SpriteEffects, Ov002_DestroySpriteEffectsStub, &gOv002_SpriteEffectsDestructor);
}

#pragma section INIT end

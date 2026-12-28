/* __sinit_ov002_022ca834: sibling of src/overlay005/sinit_ov005_021b16e4.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void Ov002_ConstructSpriteEffectsStub(void *obj);
extern void Ov002_DestroySpriteEffectsStub(void *obj);

extern char gOv002_SpriteEffects_DtorLink[];
extern char gOv002_SpriteEffects[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov002_022ca834(void) {
    Ov002_ConstructSpriteEffectsStub(gOv002_SpriteEffects);
    __register_global_object(gOv002_SpriteEffects, Ov002_DestroySpriteEffectsStub, gOv002_SpriteEffects_DtorLink);
}

#pragma section INIT end

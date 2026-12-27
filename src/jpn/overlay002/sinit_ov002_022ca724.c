/* __sinit_ov002_022ca724: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void Ov002_ConstructSpriteEffectsStub(void *obj);
extern void Ov002_DestroySpriteEffectsStub(void *obj);

extern char data_ov002_022d2810[];
extern char data_ov002_022d281c[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov002_022ca724(void) {
    Ov002_ConstructSpriteEffectsStub(data_ov002_022d281c);
    __register_global_object(data_ov002_022d281c, Ov002_DestroySpriteEffectsStub, data_ov002_022d2810);
}

#pragma section INIT end

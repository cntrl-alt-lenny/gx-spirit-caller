/* __sinit_ov002_022ca6f8: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void Ov002_ConstructDuelEffectsStub(void *obj);
extern void Ov002_DestroyDuelEffectsStub(void *obj);

extern char data_ov002_022d1a90[];
extern char data_ov002_022d1a9c[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov002_022ca6f8(void) {
    Ov002_ConstructDuelEffectsStub(data_ov002_022d1a9c);
    __register_global_object(data_ov002_022d1a9c, Ov002_DestroyDuelEffectsStub, data_ov002_022d1a90);
}

#pragma section INIT end

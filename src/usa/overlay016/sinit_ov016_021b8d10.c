/* __sinit_ov016_021b8d10: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov016_021b2a24(void *obj);
extern void func_ov016_021b2a28(void *obj);

extern char data_ov016_021ba9d8[];
extern char data_ov016_021ba9e4[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov016_021b8d10(void) {
    func_ov016_021b2a24(data_ov016_021ba9e4);
    __register_global_object(data_ov016_021ba9e4, func_ov016_021b2a28, data_ov016_021ba9d8);
}

#pragma section INIT end

/* __sinit_ov016_021b8d68: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov016_021b53e8(void *obj);
extern void func_ov016_021b53ec(void *obj);

extern char data_ov016_021baacc[];
extern char data_ov016_021baad8[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov016_021b8d68(void) {
    func_ov016_021b53e8(data_ov016_021baad8);
    __register_global_object(data_ov016_021baad8, func_ov016_021b53ec, data_ov016_021baacc);
}

#pragma section INIT end

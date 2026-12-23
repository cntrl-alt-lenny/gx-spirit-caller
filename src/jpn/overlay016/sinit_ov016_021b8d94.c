/* __sinit_ov016_021b8d94: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov016_021b5e54(void *obj);
extern void func_ov016_021b5e58(void *obj);

extern char data_ov016_021baaf8[];
extern char data_ov016_021bab04[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov016_021b8d94(void) {
    func_ov016_021b5e54(data_ov016_021bab04);
    __register_global_object(data_ov016_021bab04, func_ov016_021b5e58, data_ov016_021baaf8);
}

#pragma section INIT end

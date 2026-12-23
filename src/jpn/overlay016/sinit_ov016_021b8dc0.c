/* __sinit_ov016_021b8dc0: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov016_021b7658(void *obj);
extern void func_ov016_021b765c(void *obj);

extern char data_ov016_021bb044[];
extern char data_ov016_021bb164[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov016_021b8dc0(void) {
    func_ov016_021b7658(data_ov016_021bb164);
    __register_global_object(data_ov016_021bb164, func_ov016_021b765c, data_ov016_021bb044);
}

#pragma section INIT end

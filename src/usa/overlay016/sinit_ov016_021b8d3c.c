/* __sinit_ov016_021b8d3c: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov016_021b3970(void *obj);
extern void func_ov016_021b3974(void *obj);

extern char data_ov016_021baa80[];
extern char data_ov016_021baa8c[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov016_021b8d3c(void) {
    func_ov016_021b3970(data_ov016_021baa8c);
    __register_global_object(data_ov016_021baa8c, func_ov016_021b3974, data_ov016_021baa80);
}

#pragma section INIT end

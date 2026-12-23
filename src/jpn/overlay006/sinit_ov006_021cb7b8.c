/* __sinit_ov006_021cb7b8: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov006_021b9df0(void *obj);
extern void func_ov006_021b9df4(void *obj);

extern char data_ov006_0225c3b0[];
extern char data_ov006_0225c3bc[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb7b8(void) {
    func_ov006_021b9df0(data_ov006_0225c3bc);
    __register_global_object(data_ov006_0225c3bc, func_ov006_021b9df4, data_ov006_0225c3b0);
}

#pragma section INIT end

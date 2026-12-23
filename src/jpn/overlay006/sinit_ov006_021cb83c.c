/* __sinit_ov006_021cb83c: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov006_021c4f70(void *obj);
extern void func_ov006_021c4f74(void *obj);

extern char data_ov006_0225daf4[];
extern char data_ov006_0225db14[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb83c(void) {
    func_ov006_021c4f70(data_ov006_0225db14);
    __register_global_object(data_ov006_0225db14, func_ov006_021c4f74, data_ov006_0225daf4);
}

#pragma section INIT end

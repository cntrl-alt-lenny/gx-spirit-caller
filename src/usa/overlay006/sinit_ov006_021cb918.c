/* __sinit_ov006_021cb918: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov006_021caafc(void *obj);
extern void func_ov006_021cab00(void *obj);

extern char data_ov006_0225dfd4[];
extern char data_ov006_0225dfe0[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb918(void) {
    func_ov006_021caafc(data_ov006_0225dfe0);
    __register_global_object(data_ov006_0225dfe0, func_ov006_021cab00, data_ov006_0225dfd4);
}

#pragma section INIT end

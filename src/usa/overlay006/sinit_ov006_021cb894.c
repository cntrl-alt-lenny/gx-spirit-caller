/* __sinit_ov006_021cb894: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov006_021c6aec(void *obj);
extern void func_ov006_021c6af0(void *obj);

extern char data_ov006_0225dd88[];
extern char data_ov006_0225dd94[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb894(void) {
    func_ov006_021c6aec(data_ov006_0225dd94);
    __register_global_object(data_ov006_0225dd94, func_ov006_021c6af0, data_ov006_0225dd88);
}

#pragma section INIT end

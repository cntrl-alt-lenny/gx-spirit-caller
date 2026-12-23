/* __sinit_ov006_021cb868: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov006_021c6850(void *obj);
extern void func_ov006_021c6854(void *obj);

extern char data_ov006_0225dd44[];
extern char data_ov006_0225dd50[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb868(void) {
    func_ov006_021c6850(data_ov006_0225dd50);
    __register_global_object(data_ov006_0225dd50, func_ov006_021c6854, data_ov006_0225dd44);
}

#pragma section INIT end

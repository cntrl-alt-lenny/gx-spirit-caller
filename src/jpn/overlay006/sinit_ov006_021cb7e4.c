/* __sinit_ov006_021cb7e4: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov006_021c1448(void *obj);
extern void func_ov006_021c144c(void *obj);

extern char data_ov006_0225ca30[];
extern char data_ov006_0225ca3c[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb7e4(void) {
    func_ov006_021c1448(data_ov006_0225ca3c);
    __register_global_object(data_ov006_0225ca3c, func_ov006_021c144c, data_ov006_0225ca30);
}

#pragma section INIT end

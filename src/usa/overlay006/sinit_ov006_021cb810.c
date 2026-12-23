/* __sinit_ov006_021cb810: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov006_021c1894(void *obj);
extern void func_ov006_021c1898(void *obj);

extern char data_ov006_0225ca5c[];
extern char data_ov006_0225ca98[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb810(void) {
    func_ov006_021c1894(data_ov006_0225ca98);
    __register_global_object(data_ov006_0225ca98, func_ov006_021c1898, data_ov006_0225ca5c);
}

#pragma section INIT end

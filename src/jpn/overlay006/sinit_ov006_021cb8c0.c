/* __sinit_ov006_021cb8c0: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov006_021c7448(void *obj);
extern void func_ov006_021c744c(void *obj);

extern char data_ov006_0225de10[];
extern char data_ov006_0225de1c[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb8c0(void) {
    func_ov006_021c7448(data_ov006_0225de1c);
    __register_global_object(data_ov006_0225de1c, func_ov006_021c744c, data_ov006_0225de10);
}

#pragma section INIT end

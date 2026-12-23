/* __sinit_ov006_021cb944: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov006_021caf1c(void *obj);
extern void func_ov006_021caf20(void *obj);

extern char data_ov006_0225e00c[];
extern char data_ov006_0225e018[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb944(void) {
    func_ov006_021caf1c(data_ov006_0225e018);
    __register_global_object(data_ov006_0225e018, func_ov006_021caf20, data_ov006_0225e00c);
}

#pragma section INIT end

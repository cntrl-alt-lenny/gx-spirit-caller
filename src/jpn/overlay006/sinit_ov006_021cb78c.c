/* __sinit_ov006_021cb78c: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov006_021b5b24(void *obj);
extern void func_ov006_021b5b28(void *obj);

extern char data_ov006_0224f2d4[];
extern char data_ov006_0224f328[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb78c(void) {
    func_ov006_021b5b24(data_ov006_0224f328);
    __register_global_object(data_ov006_0224f328, func_ov006_021b5b28, data_ov006_0224f2d4);
}

#pragma section INIT end

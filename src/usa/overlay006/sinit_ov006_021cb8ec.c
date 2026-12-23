/* __sinit_ov006_021cb8ec: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov006_021c9dc0(void *obj);
extern void func_ov006_021c9dc4(void *obj);

extern char data_ov006_0225df3c[];
extern char data_ov006_0225df48[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb8ec(void) {
    func_ov006_021c9dc0(data_ov006_0225df48);
    __register_global_object(data_ov006_0225df48, func_ov006_021c9dc4, data_ov006_0225df3c);
}

#pragma section INIT end

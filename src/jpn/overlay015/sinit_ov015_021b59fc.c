/* __sinit_ov015_021b59fc: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov015_021b2234(void *obj);
extern void func_ov015_021b2248(void *obj);

extern char data_ov015_021b5c20[];
extern char data_ov015_021b5c2c[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov015_021b59fc(void) {
    func_ov015_021b2234(data_ov015_021b5c2c);
    __register_global_object(data_ov015_021b5c2c, func_ov015_021b2248, data_ov015_021b5c20);
}

#pragma section INIT end

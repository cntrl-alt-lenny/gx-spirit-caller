/* __sinit_ov010_021b887c: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov010_021b2234(void *obj);
extern void func_ov010_021b2248(void *obj);

extern char data_ov010_021b8b20[];
extern char data_ov010_021b8b2c[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov010_021b887c(void) {
    func_ov010_021b2234(data_ov010_021b8b2c);
    __register_global_object(data_ov010_021b8b2c, func_ov010_021b2248, data_ov010_021b8b20);
}

#pragma section INIT end

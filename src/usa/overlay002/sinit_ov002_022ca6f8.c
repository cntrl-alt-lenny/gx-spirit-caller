/* __sinit_ov002_022ca6f8: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov002_022b5478(void *obj);
extern void func_ov002_022b547c(void *obj);

extern char data_ov002_022d1a90[];
extern char data_ov002_022d1a9c[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov002_022ca6f8(void) {
    func_ov002_022b5478(data_ov002_022d1a9c);
    __register_global_object(data_ov002_022d1a9c, func_ov002_022b547c, data_ov002_022d1a90);
}

#pragma section INIT end

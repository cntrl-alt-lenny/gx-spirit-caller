/* __sinit_ov007_021b2e64: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov007_021b2990(void *obj);
extern void func_ov007_021b2994(void *obj);

extern char data_ov007_02233420[];
extern char data_ov007_0223342c[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov007_021b2e64(void) {
    func_ov007_021b2990(data_ov007_0223342c);
    __register_global_object(data_ov007_0223342c, func_ov007_021b2994, data_ov007_02233420);
}

#pragma section INIT end

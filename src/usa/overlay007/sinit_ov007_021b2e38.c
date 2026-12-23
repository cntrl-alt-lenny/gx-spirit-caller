/* __sinit_ov007_021b2e38: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov007_021b2460(void *obj);
extern void func_ov007_021b2464(void *obj);

extern char data_ov007_022333c4[];
extern char data_ov007_022333d0[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov007_021b2e38(void) {
    func_ov007_021b2460(data_ov007_022333d0);
    __register_global_object(data_ov007_022333d0, func_ov007_021b2464, data_ov007_022333c4);
}

#pragma section INIT end

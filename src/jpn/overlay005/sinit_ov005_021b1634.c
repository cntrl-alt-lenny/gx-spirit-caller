/* __sinit_ov005_021b1634: sibling of sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov005_021ab300(void *obj);
extern void func_ov005_021ab304(void *obj);

extern char data_ov005_021b1cd0[];
extern char data_ov005_021b1cdc[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov005_021b1634(void) {
    func_ov005_021ab300(data_ov005_021b1cdc);
    __register_global_object(data_ov005_021b1cdc, func_ov005_021ab304, data_ov005_021b1cd0);
}

#pragma section INIT end

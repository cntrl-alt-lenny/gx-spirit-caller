/* __sinit_ov005_021b1608: sibling of sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov005_021aae20(void *obj);
extern void func_ov005_021aae24(void *obj);

extern char data_ov005_021b1ca8[];
extern char data_ov005_021b1cb4[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov005_021b1608(void) {
    func_ov005_021aae20(data_ov005_021b1cb4);
    __register_global_object(data_ov005_021b1cb4, func_ov005_021aae24, data_ov005_021b1ca8);
}

#pragma section INIT end

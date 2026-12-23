/* __sinit_ov005_021b168c: sibling of sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov005_021b0a20(void *obj);
extern void func_ov005_021b0a24(void *obj);

extern char data_ov005_021b2140[];
extern char data_ov005_021b214c[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov005_021b168c(void) {
    func_ov005_021b0a20(data_ov005_021b214c);
    __register_global_object(data_ov005_021b214c, func_ov005_021b0a24, data_ov005_021b2140);
}

#pragma section INIT end

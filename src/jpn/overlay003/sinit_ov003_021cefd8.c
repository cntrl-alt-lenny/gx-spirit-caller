/* __sinit_ov003_021cefd8: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov003_021ca1d4(void *obj);
extern void func_ov003_021ca1d8(void *obj);

extern char data_ov003_021cf5e0[];
extern char data_ov003_021cf5ec[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov003_021cefd8(void) {
    func_ov003_021ca1d4(data_ov003_021cf5ec);
    __register_global_object(data_ov003_021cf5ec, func_ov003_021ca1d8, data_ov003_021cf5e0);
}

#pragma section INIT end

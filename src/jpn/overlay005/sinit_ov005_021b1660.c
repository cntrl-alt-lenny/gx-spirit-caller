/* __sinit_ov005_021b1660: sibling of sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov005_021acf50(void *obj);
extern void func_ov005_021acf54(void *obj);

extern char data_ov005_021b1d60[];
extern char data_ov005_021b1d6c[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov005_021b1660(void) {
    func_ov005_021acf50(data_ov005_021b1d6c);
    __register_global_object(data_ov005_021b1d6c, func_ov005_021acf54, data_ov005_021b1d60);
}

#pragma section INIT end

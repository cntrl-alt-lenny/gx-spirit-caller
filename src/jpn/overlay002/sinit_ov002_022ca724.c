/* __sinit_ov002_022ca724: sibling of src/overlay005/sinit_ov005_021b15dc.c.
 * See that file's header for the full template explanation. */

#include <runtime/sinit.h>

extern void func_ov002_022bda00(void *obj);
extern void func_ov002_022bda04(void *obj);

extern char data_ov002_022d2810[];
extern char data_ov002_022d281c[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov002_022ca724(void) {
    func_ov002_022bda00(data_ov002_022d281c);
    __register_global_object(data_ov002_022d281c, func_ov002_022bda04, data_ov002_022d2810);
}

#pragma section INIT end

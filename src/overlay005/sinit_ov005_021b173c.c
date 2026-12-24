/* Constructs gOv005_TreeList when the overlay is loaded and registers its destructor.
 * sinit_ov005_021b16e4.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov005_ConstructTreeList(void *obj);
extern void Ov005_DestructTreeList(void *obj);

extern char gOv005_TreeListDestructor[];
extern char gOv005_TreeList[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov005_021b173c(void) {
    Ov005_ConstructTreeList(gOv005_TreeList);
    __register_global_object(gOv005_TreeList, Ov005_DestructTreeList, gOv005_TreeListDestructor);
}

#pragma section INIT end

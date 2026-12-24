/* Constructs gOv005_Dialog when the overlay is loaded and registers its destructor.
 * sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov005_ConstructDialog(void *obj);
extern void Ov005_DestructDialog(void *obj);

extern char gOv005_DialogDestructor[];
extern char gOv005_Dialog[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov005_021b168c(void) {
    Ov005_ConstructDialog(gOv005_Dialog);
    __register_global_object(gOv005_Dialog, Ov005_DestructDialog, gOv005_DialogDestructor);
}

#pragma section INIT end

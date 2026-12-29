#include "../game/ov005_core.h"
#include "../game/destructor.h"
/* Constructs gOv005_Tree when the overlay is loaded and registers its destructor.
 * sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov005_ConstructTree(void *obj);
extern void Ov005_DestructTree(void *obj);

extern DestructorNode gOv005_TreeDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov005_021b1608(void) {
    Ov005_ConstructTree(&gOv005_Tree);
    __register_global_object(&gOv005_Tree, Ov005_DestructTree, &gOv005_TreeDestructor);
}

#pragma section INIT end

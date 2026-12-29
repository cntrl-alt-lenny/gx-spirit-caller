#include "../game/ov005_widgets.h"
#include "../game/ov005_core.h"
#include "../game/destructor.h"
/* Constructs gOv005_TreeList when the overlay is loaded and registers its destructor.
 * sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern DestructorNode gOv005_TreeListDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov005_021b1634(void) {
    Ov005_ConstructTreeList(&gOv005_TreeList);
    __register_global_object(&gOv005_TreeList, Ov005_DestructTreeList, &gOv005_TreeListDestructor);
}

#pragma section INIT end

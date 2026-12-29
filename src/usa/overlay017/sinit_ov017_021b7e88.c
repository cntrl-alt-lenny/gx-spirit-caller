#include "../game/ov017_core.h"
#include "../game/destructor.h"
/* Constructs gOv017_List when the overlay is loaded and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov017_ConstructList(void *obj);
extern void Ov017_DestructList(void *obj);

extern DestructorNode gOv017_ListDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov017_021b7e88(void) {
    Ov017_ConstructList(&gOv017_List);
    __register_global_object(&gOv017_List, Ov017_DestructList, &gOv017_ListDestructor);
}

#pragma section INIT end

#include "../game/ov019_core.h"
#include "../game/destructor.h"
/* Constructs gOv019_List before the program starts and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov019_ConstructList(void *obj);
extern void Ov019_DestructList(void *obj);

extern DestructorNode gOv019_ListDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov019_021b5974(void) {
    Ov019_ConstructList(&gOv019_List);
    __register_global_object(&gOv019_List, Ov019_DestructList, &gOv019_ListDestructor);
}

#pragma section INIT end

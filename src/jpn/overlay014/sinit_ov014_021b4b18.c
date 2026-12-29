#include "../game/ov014_core.h"
#include "../game/destructor.h"
/* Constructs gOv014_Menu before the program starts and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov014_ConstructMenu(void *obj);
extern void Ov014_DestructMenu(void *obj);

extern DestructorNode gOv014_MenuDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov014_021b4b18(void) {
    Ov014_ConstructMenu(&gOv014_Menu);
    __register_global_object(&gOv014_Menu, Ov014_DestructMenu, &gOv014_MenuDestructor);
}

#pragma section INIT end

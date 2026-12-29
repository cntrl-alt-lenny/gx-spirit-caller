#include "../game/ov016_core.h"
#include "../game/destructor.h"
/* Constructs gOv016_Menu when the overlay is loaded and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov016_ConstructMenu(void *obj);
extern void Ov016_DestructMenu(void *obj);

extern DestructorNode gOv016_MenuDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov016_021b8d10(void) {
    Ov016_ConstructMenu(&gOv016_Menu);
    __register_global_object(&gOv016_Menu, Ov016_DestructMenu, &gOv016_MenuDestructor);
}

#pragma section INIT end

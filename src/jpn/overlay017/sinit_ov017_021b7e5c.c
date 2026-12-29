#include "../game/ov017_core.h"
#include "../game/destructor.h"
/* Constructs gOv017_Menu when the overlay is loaded and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov017_ConstructMenu(void *obj);
extern void Ov017_DestructMenu(void *obj);

extern DestructorNode gOv017_MenuDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov017_021b7e5c(void) {
    Ov017_ConstructMenu(&gOv017_Menu);
    __register_global_object(&gOv017_Menu, Ov017_DestructMenu, &gOv017_MenuDestructor);
}

#pragma section INIT end

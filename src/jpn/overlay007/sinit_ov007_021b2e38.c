#include "../game/destructor.h"
#include <runtime/sinit.h>

#include "../game/ov007_core.h"

extern DestructorNode gOv007_MenuDestructor;       /* the entry in the list of objects to destroy */

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov007_021b2e38(void) {
    Ov007_ConstructMenu(&gOv007_Menu);
    __register_global_object(&gOv007_Menu, (void (*)(void *))Ov007_DestructMenu,
        &gOv007_MenuDestructor);
}

#pragma section INIT end

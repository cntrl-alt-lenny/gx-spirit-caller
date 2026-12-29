#include "../game/destructor.h"
#include <runtime/sinit.h>
#include "../game/ov009_core.h"

extern DestructorNode gOv009_DisplayDestructor;      /* the entry in the list of objects to destroy */

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov009_021ad7b4(void) {
    Ov009_ConstructDisplay(&gOv009_Display);
    __register_global_object(&gOv009_Display, (void (*)(void *))Ov009_DestroyDisplay,
        &gOv009_DisplayDestructor);
}

#pragma section INIT end

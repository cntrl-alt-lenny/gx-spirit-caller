#include "../game/destructor.h"
#include <runtime/sinit.h>
#include "../game/ov009_core.h"

extern DestructorNode gOv009_DialogDestructor;      /* the entry in the list of objects to destroy */

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov009_021ad788(void) {
    Ov009_ConstructDialog(&gOv009_Dialog);
    __register_global_object(&gOv009_Dialog, (void (*)(void *))Ov009_DestroyDialog,
        &gOv009_DialogDestructor);
}

#pragma section INIT end

#include "../game/destructor.h"
#include <runtime/sinit.h>

#include "../game/ov003_core.h"

extern DestructorNode gOv003_JankenDestructor;      /* the entry in the list of objects to destroy */

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov003_021cefd8(void) {
    Ov003_ConstructJanken(&gOv003_Janken);
    __register_global_object(&gOv003_Janken, (void (*)(void *))Ov003_DestructJanken,
        &gOv003_JankenDestructor);
}

#pragma section INIT end

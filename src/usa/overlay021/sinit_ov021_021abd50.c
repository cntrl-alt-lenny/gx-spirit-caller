#include "../game/destructor.h"
#include <runtime/sinit.h>
#include "../game/ov021_core.h"

extern DestructorNode gOv021_StaffRollDestructor;     /* the entry in the list of objects to destroy */

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov021_021abd50(void) {
    Ov021_ConstructStaffRoll(&gOv021_StaffRoll);
    __register_global_object(&gOv021_StaffRoll, (void (*)(void *))Ov021_DestructStaffRoll,
        &gOv021_StaffRollDestructor);
}

#pragma section INIT end

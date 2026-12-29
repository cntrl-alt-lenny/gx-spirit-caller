#include "../game/destructor.h"
#include <runtime/sinit.h>

#include "../game/ov007_core.h"

extern DestructorNode gOv007_ViewDestructor;       /* the entry in the list of objects to destroy */

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov007_021b2e64(void) {
    Ov007_ConstructView(&gOv007_View);
    __register_global_object(&gOv007_View, (void (*)(void *))Ov007_DestructView,
        &gOv007_ViewDestructor);
}

#pragma section INIT end

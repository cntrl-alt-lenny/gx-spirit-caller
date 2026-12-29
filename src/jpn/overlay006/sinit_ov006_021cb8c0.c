#include "../game/ov006_scene.h"
#include "../game/destructor.h"
/* Constructs the menu when the overlay is loaded, and registers its destructor. */
#include "../game/ov006_core.h"
#include <runtime/sinit.h>

extern DestructorNode gOv006_PopupDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb8c0(void) {
    Ov006_ConstructPopup(&gOv006_Popup);
    __register_global_object(&gOv006_Popup, (void (*)(void *))Ov006_DestroyPopup,
        &gOv006_PopupDestructor);
}

#pragma section INIT end

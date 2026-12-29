#include "../game/ov006_scene.h"
#include "../game/destructor.h"
/* Constructs gOv006_Drag when the overlay is loaded, and registers its destructor. */
#include "../game/ov006_core.h"
#include <runtime/sinit.h>

extern DestructorNode gOv006_DragDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb918(void) {
    Ov006_ConstructDrag(&gOv006_Drag);
    __register_global_object(&gOv006_Drag, (void (*)(void *))Ov006_DestroyDrag,
        &gOv006_DragDestructor);
}

#pragma section INIT end

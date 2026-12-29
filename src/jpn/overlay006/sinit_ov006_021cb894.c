#include "../game/ov006_scene.h"
#include "../game/destructor.h"
/* Constructs gOv006_PackInfo when the overlay is loaded, and registers its destructor. */
#include "../game/ov006_core.h"
#include <runtime/sinit.h>

extern DestructorNode gOv006_PackInfoDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb894(void) {
    Ov006_ConstructPackInfo(&gOv006_PackInfo);
    __register_global_object(&gOv006_PackInfo, (void (*)(void *))Ov006_DestroyPackInfo,
        &gOv006_PackInfoDestructor);
}

#pragma section INIT end

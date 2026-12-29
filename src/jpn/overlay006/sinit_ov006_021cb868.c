#include "../game/ov006_scene.h"
#include "../game/destructor.h"
/* Constructs gOv006_CardInfo when the overlay is loaded, and registers its destructor. */
#include "../game/ov006_core.h"
#include <runtime/sinit.h>

extern DestructorNode gOv006_CardInfoDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb868(void) {
    Ov006_ConstructCardInfo(&gOv006_CardInfo);
    __register_global_object(&gOv006_CardInfo, (void (*)(void *))Ov006_DestroyCardInfo,
        &gOv006_CardInfoDestructor);
}

#pragma section INIT end

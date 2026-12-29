#include "../game/destructor.h"
/* Constructs gOv006_CardStore when the overlay is loaded, and registers its destructor. */
#include "../game/ov006_core.h"
#include <runtime/sinit.h>

extern DestructorNode gOv006_CardStoreDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb78c(void) {
    Ov006_ConstructCardStore(&gOv006_CardStore);
    __register_global_object(&gOv006_CardStore, (void (*)(void *))Ov006_DestroyCardStore,
        &gOv006_CardStoreDestructor);
}

#pragma section INIT end

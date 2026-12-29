#include "../game/destructor.h"
/* Constructs gOv006_Dialog when the overlay is loaded, and registers its destructor. */
#include "../game/ov006_core.h"
#include <runtime/sinit.h>

extern void Ov006_ConstructDialog(Dialog *dialog);
extern void Ov006_DestroyDialog(Dialog *dialog);
extern DestructorNode gOv006_DialogDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb8ec(void) {
    Ov006_ConstructDialog(&gOv006_Dialog);
    __register_global_object(&gOv006_Dialog, (void (*)(void *))Ov006_DestroyDialog,
        &gOv006_DialogDestructor);
}

#pragma section INIT end

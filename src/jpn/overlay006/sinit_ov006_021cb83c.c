/* Constructs gOv006_PackPage when the overlay is loaded, and registers its destructor. */
#include "../game/ov006_core.h"
#include <runtime/sinit.h>

extern void Ov006_ConstructPackPage(PackPage *page);
extern void Ov006_DestroyPackPage(PackPage *page);

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb83c(void) {
    Ov006_ConstructPackPage(&gOv006_PackPage);
    __register_global_object(&gOv006_PackPage, (void (*)(void *))Ov006_DestroyPackPage,
        &gOv006_PackPageDestructor.destructor);
}

#pragma section INIT end

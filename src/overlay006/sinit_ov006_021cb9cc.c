/* Constructs the menu when the overlay is loaded, and registers its destructor. */
#include "game/ov006_core.h"
#include <runtime/sinit.h>

extern void Ov006_ConstructPopup(Popup *popup);
extern void Ov006_DestroyPopup(Popup *popup);
extern int gOv006_PopupDestructor[3];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb9cc(void) {
    Ov006_ConstructPopup(&data_ov006_0225df3c);
    __register_global_object(&data_ov006_0225df3c, (void (*)(void *))Ov006_DestroyPopup,
        gOv006_PopupDestructor);
}

#pragma section INIT end

#include "../game/destructor.h"
#include <runtime/sinit.h>
#include "../game/ov009_core.h"

extern DestructorNode gOv009_KeypadDestructor;      /* the entry in the list of objects to destroy */

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov009_021ad7e0(void) {
    Ov009_ConstructKeypad(&gOv009_Keypad);
    __register_global_object(&gOv009_Keypad, (void (*)(void *))Ov009_DestroyKeypad,
        &gOv009_KeypadDestructor);
}

#pragma section INIT end

#include "../game/ov005_local.h"
#include "../game/destructor.h"
/* Constructs gOv005_Keyboard when the overlay is loaded and registers its destructor.
 * sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov005_ConstructKeyboard(void *obj);
extern void Ov005_DestructKeyboard(void *obj);

extern DestructorNode gOv005_KeyboardDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov005_021b1660(void) {
    Ov005_ConstructKeyboard(&gOv005_Keyboard);
    __register_global_object(&gOv005_Keyboard, Ov005_DestructKeyboard, &gOv005_KeyboardDestructor);
}

#pragma section INIT end

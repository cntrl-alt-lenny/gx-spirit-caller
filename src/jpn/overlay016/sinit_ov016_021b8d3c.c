#include "../game/ov016_core.h"
#include "../game/destructor.h"
/* Constructs gOv016_CodeInput when the overlay is loaded and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov016_ConstructCodeInput(void *obj);
extern void Ov016_DestructCodeInput(void *obj);

extern DestructorNode gOv016_CodeInputDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov016_021b8d3c(void) {
    Ov016_ConstructCodeInput(&gOv016_CodeInput);
    __register_global_object(&gOv016_CodeInput, Ov016_DestructCodeInput, &gOv016_CodeInputDestructor);
}

#pragma section INIT end

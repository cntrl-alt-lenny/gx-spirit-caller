#include "../game/ov019_destructors.h"
#include "../game/ov019_core.h"
#include "../game/destructor.h"
/* Constructs gOv019_Dialog when the overlay is loaded and registers its destructor.
 * src/jpn/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov019_021b59cc(void) {
    Ov019_ConstructDialog(&gOv019_Dialog);
    __register_global_object(&gOv019_Dialog, Ov019_DestructDialog, &gOv019_DialogDestructor);
}

#pragma section INIT end

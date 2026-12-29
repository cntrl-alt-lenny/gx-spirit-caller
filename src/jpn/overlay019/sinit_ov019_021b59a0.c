#include "../game/ov019_destructors.h"
#include "../game/ov019_core.h"
#include "../game/destructor.h"
/* Constructs gOv019_Info when the overlay is loaded and registers its destructor.
 * src/jpn/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov019_021b59a0(void) {
    Ov019_ConstructInfo(&gOv019_Info);
    __register_global_object(&gOv019_Info, Ov019_DestructInfo, &gOv019_InfoDestructor);
}

#pragma section INIT end

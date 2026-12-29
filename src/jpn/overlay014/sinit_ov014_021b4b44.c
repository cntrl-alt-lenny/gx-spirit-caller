#include "../game/ov014_destructors.h"
#include "../game/ov014_core.h"
#include "../game/destructor.h"
/* Constructs gOv014_Player when the overlay is loaded and registers its destructor.
 * src/jpn/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov014_ConstructPlayer(void *obj);
extern void Ov014_DestructPlayer(void *obj);

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov014_021b4b44(void) {
    Ov014_ConstructPlayer(&gOv014_Player);
    __register_global_object(&gOv014_Player, Ov014_DestructPlayer, &gOv014_PlayerDestructor);
}

#pragma section INIT end

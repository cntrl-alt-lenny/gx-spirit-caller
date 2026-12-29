#include "../game/ov017_core.h"
#include "../game/destructor.h"
/* Constructs gOv017_Player when the overlay is loaded and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov017_ConstructPlayer(void *obj);
extern void Ov017_DestructPlayer(void *obj);

extern DestructorNode gOv017_PlayerDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov017_021b7eb4(void) {
    Ov017_ConstructPlayer(&gOv017_Player);
    __register_global_object(&gOv017_Player, Ov017_DestructPlayer, &gOv017_PlayerDestructor);
}

#pragma section INIT end

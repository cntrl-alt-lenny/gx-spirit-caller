#include "../game/ov016_core.h"
#include "../game/destructor.h"
/* Constructs gOv016_Roster when the overlay is loaded and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov016_ConstructRoster(void *obj);
extern void Ov016_DestructRoster(void *obj);

extern DestructorNode gOv016_RosterDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov016_021b8d94(void) {
    Ov016_ConstructRoster(&gOv016_Roster);
    __register_global_object(&gOv016_Roster, Ov016_DestructRoster, &gOv016_RosterDestructor);
}

#pragma section INIT end

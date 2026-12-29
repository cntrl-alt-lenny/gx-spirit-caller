#include "../game/ov016_core.h"
#include "../game/destructor.h"
/* Constructs gOv016_Dialog when the overlay is loaded and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov016_ConstructDialog(void *obj);
extern void Ov016_DestructDialog(void *obj);

extern DestructorNode gOv016_DialogDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov016_021b8d68(void) {
    Ov016_ConstructDialog(&gOv016_Dialog);
    __register_global_object(&gOv016_Dialog, Ov016_DestructDialog, &gOv016_DialogDestructor);
}

#pragma section INIT end

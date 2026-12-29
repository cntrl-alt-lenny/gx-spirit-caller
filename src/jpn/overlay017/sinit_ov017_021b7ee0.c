#include "../game/ov017_core.h"
#include "../game/destructor.h"
/* Constructs gOv017_Dialog when the overlay is loaded and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov017_ConstructDialog(void *obj);
extern void Ov017_DestructDialog(void *obj);

extern DestructorNode gOv017_DialogDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov017_021b7ee0(void) {
    Ov017_ConstructDialog(&gOv017_Dialog);
    __register_global_object(&gOv017_Dialog, Ov017_DestructDialog, &gOv017_DialogDestructor);
}

#pragma section INIT end

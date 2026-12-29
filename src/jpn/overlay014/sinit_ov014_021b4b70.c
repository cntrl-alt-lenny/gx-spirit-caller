#include "../game/ov014_core.h"
#include "../game/destructor.h"
/* Constructs gOv014_Dialog before the program starts and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov014_ConstructDialog(void *obj);
extern void Ov014_DestructDialog(void *obj);

extern DestructorNode gOv014_DialogDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov014_021b4b70(void) {
    Ov014_ConstructDialog(&gOv014_Dialog);
    __register_global_object(&gOv014_Dialog, Ov014_DestructDialog, &gOv014_DialogDestructor);
}

#pragma section INIT end

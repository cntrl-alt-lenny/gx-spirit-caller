#include "../game/ov004_core.h"
#include "../game/destructor.h"
/* Construct the dialog and register its destructor. */

#include <runtime/sinit.h>

extern void Ov004_ConstructDialog(void *obj);
extern void Ov004_DestroyDialog(void *obj);

extern DestructorNode gOv004_DialogDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov004_022097fc(void) {
    Ov004_ConstructDialog(&gOv004_Dialog);
    __register_global_object(&gOv004_Dialog, Ov004_DestroyDialog, &gOv004_DialogDestructor);
}

#pragma section INIT end

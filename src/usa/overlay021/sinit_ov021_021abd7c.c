#include "../game/destructor.h"
#include <runtime/sinit.h>
#include "../game/ov021_core.h"

extern DestructorNode gOv021_PairGameDestructor;     /* the entry in the list of objects to destroy */

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov021_021abd7c(void) {
    Ov021_ConstructPairGame(&gOv021_PairGame);
    __register_global_object(&gOv021_PairGame, (void (*)(void *))Ov021_DestructPairGame,
        &gOv021_PairGameDestructor);
}

#pragma section INIT end

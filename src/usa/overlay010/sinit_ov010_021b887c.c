#include "../game/destructor.h"
/* Constructs gOv010_ScrollBar when the overlay is loaded and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

#include "../game/ov010_core.h"

extern DestructorNode gOv010_ScrollBarDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov010_021b887c(void) {
    Ov010_ConstructScrollBar(&gOv010_ScrollBar);
    __register_global_object(&gOv010_ScrollBar, (void (*)(void *))Ov010_DestructScrollBar,
        &gOv010_ScrollBarDestructor);
}

#pragma section INIT end

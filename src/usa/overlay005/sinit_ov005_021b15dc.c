#include "../game/ov005_core.h"
#include "../game/destructor.h"
/* Constructs gOv005_ScrollBar when the overlay is loaded and registers its destructor.
 *
 * mwccarm makes such a function for each file with C++ objects that need a constructor. The ones of
 * all overlays look the same; __register_global_object is in main, and libs/runtime/README.md says
 * more about it. The pragmas put the function into the section .init. */

#include <runtime/sinit.h>

extern void Ov005_ConstructScrollBar(void *obj);
extern void Ov005_DestructScrollBar(void *obj);

extern DestructorNode gOv005_ScrollBarDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov005_021b15dc(void) {
    Ov005_ConstructScrollBar(&gOv005_ScrollBar);
    __register_global_object(&gOv005_ScrollBar, Ov005_DestructScrollBar, &gOv005_ScrollBarDestructor);
}

#pragma section INIT end

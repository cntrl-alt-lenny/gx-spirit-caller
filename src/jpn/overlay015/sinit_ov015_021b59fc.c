/* Constructs gOv015_ScrollBar when the overlay is loaded and registers its destructor.
 * src/overlay005/sinit_ov005_021b15dc.c explains the pattern. */

#include <runtime/sinit.h>

extern void Ov015_ConstructScrollBar(void *obj);
extern void Ov015_DestructScrollBar(void *obj);

extern char gOv015_ScrollBarDestructor[];
extern char gOv015_ScrollBar[];

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov015_021b59fc(void) {
    Ov015_ConstructScrollBar(gOv015_ScrollBar);
    __register_global_object(gOv015_ScrollBar, Ov015_DestructScrollBar,
        gOv015_ScrollBarDestructor);
}

#pragma section INIT end

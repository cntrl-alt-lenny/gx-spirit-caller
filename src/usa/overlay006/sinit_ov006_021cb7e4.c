#include "../game/destructor.h"
/* Constructs gOv006_ModelView when the overlay is loaded, and registers its destructor. */
#include "../game/ov006_core.h"
#include <runtime/sinit.h>

extern void Ov006_ConstructModelView(ModelView *view);
extern void Ov006_DestroyModelView(ModelView *view);
extern DestructorNode gOv006_ModelViewDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb7e4(void) {
    Ov006_ConstructModelView(&gOv006_ModelView);
    __register_global_object(&gOv006_ModelView, (void (*)(void *))Ov006_DestroyModelView,
        &gOv006_ModelViewDestructor);
}

#pragma section INIT end

#include "../game/destructor.h"
/* Constructs gOv006_ListPage when the overlay is loaded, and registers its destructor. */
#include "../game/ov006_core.h"
#include <runtime/sinit.h>

extern void Ov006_ConstructListPage(ListPage *page);
extern void Ov006_DestroyListPage(ListPage *page);
extern DestructorNode gOv006_ListPageDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb7b8(void) {
    Ov006_ConstructListPage(&gOv006_ListPage);
    __register_global_object(&gOv006_ListPage, (void (*)(void *))Ov006_DestroyListPage,
        &gOv006_ListPageDestructor);
}

#pragma section INIT end

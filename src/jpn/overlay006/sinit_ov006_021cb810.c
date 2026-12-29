/* Constructs gOv006_RecipePage when the overlay is loaded, and registers its destructor. */
#include "../game/ov006_core.h"
#include <runtime/sinit.h>

extern void Ov006_ConstructRecipePage(RecipePage *page);
extern void Ov006_DestroyRecipePage(RecipePage *page);

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb810(void) {
    Ov006_ConstructRecipePage(&gOv006_RecipePage);
    __register_global_object(&gOv006_RecipePage, (void (*)(void *))Ov006_DestroyRecipePage,
        &gOv006_RecipePageDestructor.destructor);
}

#pragma section INIT end

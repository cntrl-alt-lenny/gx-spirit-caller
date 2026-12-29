#include "../game/destructor.h"
/* Constructs gOv006_Glyphs when the overlay is loaded, and registers its destructor. */
#include "../game/ov006_core.h"
#include <runtime/sinit.h>

extern void Ov006_ConstructGlyphs(Glyphs *glyphs);
extern void Ov006_DestroyGlyphs(Glyphs *glyphs);
extern DestructorNode gOv006_GlyphsDestructor;

#pragma define_section INIT ".init" abs32 RX
#pragma section INIT begin

void __sinit_ov006_021cb944(void) {
    Ov006_ConstructGlyphs(&gOv006_Glyphs);
    __register_global_object(&gOv006_Glyphs, (void (*)(void *))Ov006_DestroyGlyphs,
        &gOv006_GlyphsDestructor);
}

#pragma section INIT end

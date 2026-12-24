/* Clears a portrait. */
#include <nitro/mi.h>

#include "../game/ov000_story.h"

void Ov000_InitPortrait(Portrait *portrait) {
    Fill32(0, portrait, sizeof(Portrait));
    portrait->blinking = 1;
    portrait->order = 17;
    portrait->shown = 1;
}

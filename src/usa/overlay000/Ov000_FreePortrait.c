/* Frees the files of a portrait. Returns 0 in any case. */
#include "../game/ov000_story.h"

int Ov000_FreePortrait(Portrait *portrait) {
    if (portrait->loaded[0] == 0) {
        return (int)portrait->loaded[0];
    }
    SpriteSet_Free(portrait->animations, portrait->sprites, portrait->loaded);
    portrait->loaded[1] = 0;
    portrait->loaded[0] = 0;
    return 0;
}

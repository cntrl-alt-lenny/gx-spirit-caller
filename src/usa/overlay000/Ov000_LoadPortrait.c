/* Loads the picture of a person into a portrait. */
#include "../game/ov000_story.h"

void Ov000_LoadPortrait(Portrait *portrait, int person, int paletteSize) {
    char *paths[4];
    char buffers[4][64];
    int i;
    char *p = buffers[0];

    for (i = 0; i < 4; i++) {
        paths[i] = p;
        paths[i][0] = '\0';
        p += 64;
    }
    Ov000_WritePortraitPaths(person, paths);
    Ov000_LoadPortraitFiles(portrait, paths, paletteSize);
    portrait->animated = 1;
    portrait->person = person;
}

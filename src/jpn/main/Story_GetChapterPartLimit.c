#include "../game/story_chapters.h"
#include "../game/story_tables.h"

/* Story_GetChapterPartLimit: byte-lookup table[arg - 1]. */

unsigned int Story_GetChapterPartLimit(int idx) {
    return gStoryChapterPartLimits[idx - 1];
}

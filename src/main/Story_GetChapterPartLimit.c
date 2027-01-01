#include "game/story_chapters.h"
#include "game/story_tables.h"

/* The last part of a chapter; chapters count from 1. */
unsigned int Story_GetChapterPartLimit(int chapter) {
    return gStoryChapterPartLimits[chapter - 1];
}

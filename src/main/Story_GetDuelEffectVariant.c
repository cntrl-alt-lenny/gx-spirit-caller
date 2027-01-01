#include "game/story_chapters.h"
#include "game/story_events.h"

/* 0 up to chapter 20, 1 in chapters 21 and 22, 2 from chapter 23 on. The two other calls have no
 * effect. */
int Story_GetDuelEffectVariant(void) {
    int chapter;

    GetSystemWork();
    chapter = Story_GetChapter();
    Story_GetPart();
    if (chapter >= 23) {
        return 2;
    }
    if (chapter >= 21) {
        return 1;
    }
    return 0;
}

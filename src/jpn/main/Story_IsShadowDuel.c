#include "../game/system_calls.h"

extern StoryRequest *SysWork_GetStoryEvent(void);
extern int Story_GetChapter(void);
extern const CharParam gDuelistParams[];

/* Is a duel against the duelist of the current story event a shadow duel? For four duelists that
 * depends on the chapter. */
int Story_IsShadowDuel(void) {
    int isShadowDuel;

    GetSystemWork();
    switch (SysWork_GetStoryEvent()->duelist) {
    case 56:
        return Story_GetChapter() < 45 ? 1 : 0;
    case 54:
        return Story_GetChapter() <= 27 ? 1 : 0;
    case 55:
        return Story_GetChapter() <= 28 ? 1 : 0;
    case 59:
        return Story_GetChapter() <= 33 ? 1 : 0;
    }
    isShadowDuel = 1;
    if (gDuelistParams[SysWork_GetStoryEvent()->duelist].kind != CHAR_SHADOW) {
        if (!(SysWork_GetStoryEvent()->flags & STORY_SHADOW_DUEL)) {
            isShadowDuel = 0;
        }
    }
    return isShadowDuel;
}

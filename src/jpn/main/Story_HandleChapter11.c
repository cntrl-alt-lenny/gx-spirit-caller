/* Chapter 11. */
#include "../game/system_work.h"

extern int SysWork_GetDay(void);
extern int SysWork_GetDuelResult(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter11(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int s;
    int x;

    if (system->unk8d8 == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }

    s = system->unk924;
    if (s == 1) {
        goto state1;
    }
    if (s == 2) {
        goto state2;
    }
    if (s == 3) {
        goto state3;
    }
    return;

state1:
    system->unk924 = 3;
state3:
    if (StoryEvent_GetTrigger(event) != 4) {
        return;
    }
    if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
        return;
    }
    event->chapterScript = 0x000b0100;
    x = *(int *)((char *)system + 0x8e0);
    x = (x & ~1) | 1;
    *(int *)((char *)system + 0x8e0) = x;
    return;

state2:
    if (system->storyChosen != 0) {
        return;
    }
    if (SysWork_GetDuelResult() == 0) {
        event->chapterScript = 0x000b0102;
    } else {
        event->chapterScript = 0x000b0101;
    }
}

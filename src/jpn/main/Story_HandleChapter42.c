/* Chapter 42. */
#include "../game/system_work.h"

extern int SysWork_GetTimeSlot(void);
extern unsigned short SysWork_GetDay(void);
extern int SysWork_IsWeekday(void);

void Story_HandleChapter42(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    unsigned int v;

    if (system->unk8d8 == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }
    v = SysWork_GetDay();
    if (v < (unsigned int)(system->storyDay) + 3) {
        return;
    }
    if (SysWork_IsWeekday() == 0) {
        return;
    }
    if (SysWork_GetTimeSlot() == 5) {
        event->chapterScript = 0x002a0100;
    }
}

/* Chapter 36. */
#include "../game/system_work.h"

extern int SysWork_GetTimeSlot(void);
extern unsigned short SysWork_GetDay(void);
extern int SysWork_IsWeekday(void);

void Story_HandleChapter36(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    unsigned int v;

    if (system->unk8d8 == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }
    if (SysWork_IsWeekday() == 0) {
        return;
    }
    if (SysWork_GetTimeSlot() != 5) {
        return;
    }
    v = SysWork_GetDay();
    if (v >= (unsigned int)(system->storyDay) + 1) {
        event->chapterScript = 0x00240100;
    }
}

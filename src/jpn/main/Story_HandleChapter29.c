/* Chapter 29. */
#include "../game/system_work.h"

extern int SysWork_IsWeekday(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_GetPartOfDay(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int place);
extern void SysWork_MarkStoryDay(void);

void Story_HandleChapter29(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() >= (unsigned int)(system->storyDay + 1)) {
            event->chapterScript = 0x001d0100;
        }
        return;
    case 2:
        if (SysWork_GetPlace() != 0x6a) {
            return;
        }
        if (SysWork_GetPartOfDay() != 2) {
            return;
        }
        event->chapterScript = 0x001d0200;
        *(int *)((char *)system + 0x900) |= 0x1000000;
        return;
    case 3:
        event->chapterScript = 0x001d0300;
        return;
    case 4:
        event->chapterScript = 0x001d0400;
        return;
    case 5:
        switch (system->unk924) {
        case 1:
            system->unk924 = 4;
        case 4:
            event->chapterScript = 0x001d0500;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x001d0501;
                return;
            } else {
                event->chapterScript = 0x001d0502;
                return;
            }
            return;
        case 2:
            event->chapterScript = 0x001d0503;
            *(int *)((char *)system + 0x900) &= ~0x1000000;
            SysWork_MarkStoryDay();
            return;
        }
        break;
    case 6:
        event->chapterScript = 0x001d0600;
        SysWork_OpenPlace(0x7a);
        return;
    }
}

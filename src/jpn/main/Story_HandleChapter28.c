/* Chapter 28. */
#include "../game/system_work.h"

extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_OpenPlace(int place);
extern void Academy_ClosePlace(int place);
extern void SysWork_AddMapMark(int place);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter28(StoryRequest *event) {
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
        event->chapterScript = 0x001c0100;
        SysWork_OpenPlace(0x78);
        *(int *)((char *)system + 0x900) |= 0x1000000;
        return;
    case 2:
        if (StoryEvent_GetTrigger(event) != 3) {
            return;
        }
        if (SysWork_GetPlace() != 0x78) {
            return;
        }
        event->chapterScript = 0x001c0200;
        Academy_ClosePlace(0x78);
        return;
    case 3:
        if (StoryEvent_GetTrigger(event) == 5) {
            event->chapterScript = 0x001c0300;
        }
        return;
    case 4:
        event->chapterScript = 0x001c0400;
        return;
    case 5:
        event->chapterScript = 0x001c0500;
        return;
    case 6:
        event->chapterScript = 0x001c0600;
        *(int *)((char *)system + 0x900) &= ~0x1000000;
        return;
    case 7:
        if (StoryEvent_GetTrigger(event) != 8) {
            return;
        }
        event->chapterScript = 0x001c0700;
        SysWork_AddMapMark(7);
        *(int *)((char *)system + 0x900) |= 0x1000000;
        return;
    case 8:
        switch (system->unk924) {
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x65) {
                return;
            }
            if (SysWork_GetDuelist() != 7) {
                return;
            }
            event->chapterScript = 0x001c0800;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x001c0801;
                return;
            } else {
                event->chapterScript = 0x001c0802;
                return;
            }
        case 2:
            event->chapterScript = 0x001c0803;
            SysWork_MarkStoryDay();
            *(int *)((char *)system + 0x900) &= ~0x1000000;
            SysWork_RemoveMapMark(7);
            return;
        }
        return;
    }
}

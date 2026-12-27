/* Chapter 14. */
#include "../game/system_work.h"

extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned short SysWork_GetDay(void);
extern int SysWork_IsMondayToThursday(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int place);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int place);
extern void Academy_ClosePlace(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);
extern unsigned Ov000_GetMenuChoice(void);

void Story_HandleChapter14(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 0:
        break;
    case 1:
        if (SysWork_IsMondayToThursday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() == 5) {
            event->chapterScript = 0xe0100;
        }
        break;
    case 2:
        event->chapterScript = 0xe0200;
        SysWork_MarkStoryDay();
        break;
    case 3:
        switch (system->unk924) {
        case 1:
            system->unk924 = 3;
        case 3:
            if (SysWork_IsWeekday() == 0) {
                return;
            }
            if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
                return;
            }
            if (SysWork_GetTimeSlot() == 5) {
                event->chapterScript = 0xe0300;
            }
            break;
        case 2:
            event->chapterScript = 0xe0301;
            break;
        }
        break;
    case 4:
        event->chapterScript = 0xe0400;
        SysWork_OpenPlace(0x7b);
        *(unsigned int *)((char *)system + 0x900) |= 0x1000000;
        break;
    case 5:
        switch (system->unk924) {
        case 0:
            break;
        case 1:
            system->unk924 = 4;
        case 4:
            event->chapterScript = 0xe0500;
            *(unsigned int *)((char *)system + 0x8e0) = (*(unsigned int *)((char *)system + 0x8e0) &
                ~1) | 1;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0xe0504;
                if (system->keepStoryDay == 0) {
                    --system->unk924;
                }
            } else {
                event->chapterScript = 0xe0502;
            }
            break;
        case 2:
            event->chapterScript = 0xe0503;
            if (system->keepStoryDay == 0) {
                system->chapter = 0xe;
                system->part = 3;
                system->unk924 = 4;
                *(unsigned int *)((char *)system + 0x8e0) |= 4;
            }
            if (system->keepStoryDay == 0) {
                SysWork_SetPlace(0);
            }
            break;
        }
        break;
    case 6:
        switch (system->unk924) {
        case 0:
            break;
        case 1:
            system->unk924 = 4;
        case 4:
            if (StoryEvent_GetTrigger(event) != 3) {
                return;
            }
            if (SysWork_GetPlace() != 0x7b) {
                return;
            }
            event->chapterScript = 0xe0600;
            *(unsigned int *)((char *)system + 0x8e0) = (*(unsigned int *)((char *)system + 0x8e0) &
                ~1) | 1;
            break;
        case 3:
            if (Ov000_GetMenuChoice() == 2) {
                system->chapter = 0xe;
                system->part = 6;
                system->unk924 = 4;
                *(unsigned int *)((char *)system + 0x8e0) |= 4;
                SysWork_SetPlace(0);
                *(unsigned int *)((char *)system + 0x8e0) |= 4;
            } else {
                if (system->storyChosen != 0) {
                    return;
                }
                if (SysWork_GetDuelResult() == 0) {
                    event->chapterScript = 0xe0601;
                } else {
                    event->chapterScript = 0xe0602;
                }
            }
            break;
        case 2:
            event->chapterScript = 0xe0603;
            SysWork_MarkStoryDay();
            Academy_ClosePlace(0x7b);
            *(unsigned int *)((char *)system + 0x900) &= ~0x1000000;
            break;
        }
        break;
    }
}

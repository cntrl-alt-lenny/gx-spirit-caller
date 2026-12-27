/* Chapter 44. */
#include "../game/system_work.h"

/* These forwarders preserve the return value consumed by this caller. */
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int place);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int place);
extern void Academy_ClosePlace(int place);
extern void MapPlace_Open(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);
extern unsigned Ov000_GetMenuChoice(void);

void Story_HandleChapter44(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int x;

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        switch (system->unk924) {
        case 0:
            break;
        case 1:
            system->unk924 = 5;
        case 5:
            if (SysWork_IsWeekday() == 0) {
                return;
            }
            if (SysWork_GetDay() < system->storyDay + 1) {
                return;
            }
            if (SysWork_GetTimeSlot() != 5) {
                return;
            }
            event->chapterScript = 0x002c0100;
            SysWork_OpenPlace(0x7b);
            *(int *)((char *)system + 0x900) |= 0x1000000;
            break;
        case 4:
            if (StoryEvent_GetTrigger(event) != 3) {
                return;
            }
            if (SysWork_GetPlace() != 0x7b) {
                return;
            }
            event->chapterScript = 0x002c0101;
            x = *(int *)((char *)system + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)((char *)system + 0x8e0) = x;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x002c0105;
                if (system->keepStoryDay == 0) {
                    --system->unk924;
                }
                SysWork_MarkStoryDay();
            } else {
                event->chapterScript = 0x002c0103;
            }
            break;
        case 2:
            event->chapterScript = 0x002c0104;
            if (system->keepStoryDay == 0) {
                system->part = 1;
                system->unk924 = 5;
            }
            if (system->keepStoryDay == 0) {
                SysWork_SetPlace(0);
            }
            break;
        }
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) != 3) {
            return;
        }
        if (SysWork_GetPlace() != 0x7b) {
            return;
        }
        event->chapterScript = 0x002c0200;
        if (system->keepStoryDay == 0) {
            SysWork_SetPlace(0);
        }
        break;
    case 3:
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
            event->chapterScript = 0x002c0300;
            x = *(int *)((char *)system + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)((char *)system + 0x8e0) = x;
            break;
        case 3:
            if (Ov000_GetMenuChoice() == 2) {
                system->chapter = 0x2c;
                system->part = 3;
                system->unk924 = 1;
                *(int *)((char *)system + 0x8e0) |= 4;
                SysWork_SetPlace(0);
                return;
            }
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x002c0304;
                if (system->keepStoryDay == 0) {
                    --system->unk924;
                }
                SysWork_MarkStoryDay();
                *(int *)((char *)system + 0x900) &= ~0x1000000;
                Academy_ClosePlace(0x7b);
                MapPlace_Open(8);
                MapPlace_Open(12);
                MapPlace_Open(10);
                MapPlace_Open(11);
            } else {
                event->chapterScript = 0x002c0302;
            }
            break;
        case 2:
            event->chapterScript = 0x002c0303;
            if (system->keepStoryDay == 0) {
                system->part = 3;
                system->unk924 = 5;
            }
            if (system->keepStoryDay == 0) {
                SysWork_SetPlace(0);
            }
            break;
        }
        break;
    }
}

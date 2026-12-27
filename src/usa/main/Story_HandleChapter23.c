/* Chapter 23. */
#include "../game/system_work.h"

extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_IsMondayToThursday(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int Save_GetSchoolLevel(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void SysWork_SetSecondShipEnabled(unsigned int value);
extern void SysWork_OpenPlace(int place);
extern void Academy_ClosePlace(int place);
extern void SysWork_SetBackgroundVariant(unsigned int value);
extern char *MapPlace_GetBits(void);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter23(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int *flags;
    int x;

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
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if ((int)Save_GetSchoolLevel() >= 15) {
            event->chapterScript = 0x00170100;
        }
        break;
    case 2:
        event->chapterScript = 0x00170200;
        SysWork_MarkStoryDay();
        break;
    case 3:
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
            return;
        }
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        event->chapterScript = 0x00170300;
        SysWork_OpenPlace(0x7b);
        flags = (int *)MapPlace_GetBits();
        *flags |= 0x2000;
        break;
    case 4:
        event->chapterScript = 0x00170400;
        *(int *)((char *)system + 0x900) |= 0x1000000;
        break;
    case 5:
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
            event->chapterScript = 0x00170500;
            x = *(int *)((char *)system + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)((char *)system + 0x8e0) = x;
            flags = (int *)MapPlace_GetBits();
            *flags &= ~0x2000;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x00170504;
                if (system->keepStoryDay == 0) {
                    system->unk924 -= 1;
                }
                *(int *)((char *)system + 0x900) &= ~0x1000000;
                Academy_ClosePlace(0x7b);
            } else {
                event->chapterScript = 0x00170502;
            }
            break;
        case 2:
            event->chapterScript = 0x00170503;
            if (system->keepStoryDay == 0) {
                system->part = 5;
                system->unk924 = 5;
            }
            break;
        }
        break;
    case 6:
        event->chapterScript = 0x00170600;
        SysWork_MarkStoryDay();
        SysWork_SetBackgroundVariant(1);
        SysWork_SetSecondShipEnabled(1);
        break;
    }
}

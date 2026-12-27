/* Chapter 21. */
#include "../game/system_work.h"

extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int Save_GetSchoolLevel(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int place);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int place);
extern void Academy_ClosePlace(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);
extern unsigned Ov000_GetMenuChoice(void);

void Story_HandleChapter21(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int x;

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
        if ((int)Save_GetSchoolLevel() < 13) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
            return;
        }
        event->chapterScript = 0x00150100;
        x = *(int *)((char *)system + 0x900);
        x |= 0x1000000;
        *(int *)((char *)system + 0x900) = x;
        SysWork_OpenPlace(0x7b);
        break;
    case 2:
        switch (system->unk924) {
        case 0:
            break;
        case 1:
            system->unk924 = 5;
        case 5:
            if (StoryEvent_GetTrigger(event) != 3) {
                return;
            }
            if (SysWork_GetPlace() != 0x7b) {
                return;
            }
            event->chapterScript = 0x00150200;
            x = *(int *)((char *)system + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)((char *)system + 0x8e0) = x;
            break;
        case 4:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x00150201;
                if (system->keepStoryDay == 0) {
                    system->unk924 -= 1;
                }
            } else {
                event->chapterScript = 0x00150202;
            }
            break;
        case 3:
            event->chapterScript = 0x00150203;
            if (system->keepStoryDay == 0) {
                system->part = 2;
                system->unk924 = 6;
            }
            break;
        case 2:
            event->chapterScript = 0x00150204;
            SysWork_MarkStoryDay();
            SysWork_SetPlace(0);
            break;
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
            event->chapterScript = 0x00150300;
            x = *(int *)((char *)system + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)((char *)system + 0x8e0) = x;
            break;
        case 3:
            if (Ov000_GetMenuChoice() == 2) {
                system->chapter = 0x15;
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
                event->chapterScript = 0x00150304;
                *(int *)((char *)system + 0x900) &= ~0x1000000;
                SysWork_MarkStoryDay();
                Academy_ClosePlace(0x7b);
                if (system->keepStoryDay == 0) {
                    system->unk924 -= 1;
                }
            } else {
                event->chapterScript = 0x00150302;
            }
            break;
        case 2:
            event->chapterScript = 0x00150303;
            if (system->keepStoryDay == 0) {
                system->part = 3;
                system->unk924 = 5;
            }
            break;
        }
        break;
    }
}

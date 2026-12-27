/* Chapter 35. */
#include "../game/system_work.h"

extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned short SysWork_GetDay(void);
extern int SysWork_GetWeekday();
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int place);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int place);
extern void Academy_ClosePlace(int place);
extern void SysWork_SetBackgroundVariant(unsigned int value);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);
extern unsigned Ov000_GetMenuChoice(void);

void Story_HandleChapter35(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_GetWeekday() == 1 || SysWork_GetWeekday() == 2 || SysWork_GetWeekday() == 3) {
            if (SysWork_GetTimeSlot() != 5) {
                return;
            }
            if ((unsigned int)SysWork_GetDay() >= (unsigned int)system->storyDay + 1) {
                event->chapterScript = 0x00230100;
            }
        }
        return;
    case 2:
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        event->chapterScript = 0x00230200;
        SysWork_MarkStoryDay();
        return;
    case 3:
        switch (system->unk924) {
        case 1:
            system->unk924 = 5;
        case 5:
            if (SysWork_IsWeekday() == 0) {
                return;
            }
            if ((unsigned int)SysWork_GetDay() < (unsigned int)system->storyDay + 1) {
                return;
            }
            if (SysWork_GetTimeSlot() != 5) {
                return;
            }
            event->chapterScript = 0x00230300;
            *(int *)((char *)system + 0x900) |= 0x1000000;
            SysWork_OpenPlace(0x7b);
            return;
        case 4:
            if (StoryEvent_GetTrigger(event) != 3) {
                return;
            }
            if (SysWork_GetPlace() != 0x7b) {
                return;
            }
            event->chapterScript = 0x00230301;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (Ov000_GetMenuChoice() == 2) {
                system->chapter = 0x23;
                system->part = 3;
                system->unk924 = 4;
                *(int *)((char *)system + 0x8e0) |= 4;
                SysWork_SetPlace(0);
                return;
            }
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x00230302;
                return;
            }
            event->chapterScript = 0x00230303;
            return;
        case 2:
            event->chapterScript = 0x00230304;
            SysWork_MarkStoryDay();
            Academy_ClosePlace(0x7b);
            SysWork_SetBackgroundVariant(2);
            *(int *)((char *)system + 0x900) &= ~0x1000000;
            return;
        }
    }
}

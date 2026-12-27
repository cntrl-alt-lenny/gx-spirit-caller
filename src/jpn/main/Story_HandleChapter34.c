/* Chapter 34. */
#include "../game/system_work.h"

extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int place);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int place);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter34(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        switch (system->unk924) {
        case 1:
            system->unk924 = 3;
        case 3:
            if (SysWork_IsWeekday() == 0) {
                return;
            }
            if (SysWork_GetTimeSlot() != 0) {
                return;
            }
            if (StoryEvent_GetTrigger(event) != 4) {
                return;
            }
            if ((unsigned int)SysWork_GetDay() >= (unsigned int)system->storyDay + 1) {
                event->chapterScript = 0x00220100;
            }
            return;
        case 2:
            event->chapterScript = 0x00220101;
            return;
        }
        return;
    case 2:
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        if (SysWork_GetPartOfDay() != 2) {
            return;
        }
        event->chapterScript = 0x00220200;
        SysWork_AddMapMark(5);
        *(int *)((char *)system + 0x900) |= 0x1000000;
        return;
    case 3:
        switch (system->unk924) {
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x65) {
                return;
            }
            if (SysWork_GetDuelist() != 5) {
                return;
            }
            event->chapterScript = 0x00220300;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x00220304;
                if (system->keepStoryDay == 0) {
                    --system->unk924;
                }
                SysWork_MarkStoryDay();
                SysWork_RemoveMapMark(5);
                *(int *)((char *)system + 0x900) &= ~0x1000000;
                return;
            }
            event->chapterScript = 0x00220302;
            return;
        case 2:
            event->chapterScript = 0x00220303;
            if (system->keepStoryDay == 0) {
                system->part = 3;
                system->unk924 = 5;
            }
            if (system->keepStoryDay == 0) {
                SysWork_SetPlace(0);
            }
            return;
        }
        break;
    case 4:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)system->storyDay + 2) {
            return;
        }
        event->chapterScript = 0x00220400;
        SysWork_MarkStoryDay();
        return;
    }
}

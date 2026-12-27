/* Chapter 8. */
#include "../game/system_work.h"

extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_IsMondayToThursday(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int place);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter8(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_IsMondayToThursday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
            return;
        }
        event->chapterScript = 0x80100;
        SysWork_MarkStoryDay();
        return;
    case 2:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
            return;
        }
        event->chapterScript = 0x80200;
        SysWork_OpenPlace(0x7b);
        *(unsigned int *)((char *)system + 0x900) |= 0x1000000;
        return;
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
            event->chapterScript = 0x80300;
            *(unsigned int *)((char *)system + 0x8e0) = (*(unsigned int *)((char *)system + 0x8e0) &
                ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x80304;
                if (system->keepStoryDay == 0) {
                    --system->unk924;
                }
                SysWork_MarkStoryDay();
                *(unsigned int *)((char *)system + 0x900) &= ~0x1000000;
            } else {
                event->chapterScript = 0x80302;
            }
            return;
        case 2:
            event->chapterScript = 0x80303;
            if (system->keepStoryDay == 0) {
                system->part = 3;
                system->unk924 = 5;
            }
            if (system->keepStoryDay != 0) {
                return;
            }
            SysWork_SetPlace(0);
            return;
        }
        break;
    }
}

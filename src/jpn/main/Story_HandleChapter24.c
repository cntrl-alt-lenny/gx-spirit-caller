/* Chapter 24. */
#include "../game/system_work.h"

extern int SysWork_GetTimeSlot(void);
extern int SysWork_GetDay(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_IsMondayToThursday(void);
extern int SysWork_GetPlace(void);
extern void SysWork_OpenPlace(int place);
extern void Academy_ClosePlace(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter24(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }

    switch (system->part) {
    case 1:
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        if (SysWork_IsMondayToThursday() == 0) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 2)) {
            return;
        }
        event->chapterScript = 0x00180100;
        SysWork_MarkStoryDay();
        *(int *)((char *)system + 0x8f8) |= 0x800;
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
        if (StoryEvent_GetTrigger(event) != 5) {
            return;
        }
        event->chapterScript = 0x00180200;
        SysWork_OpenPlace(0x78);
        *(int *)((char *)system + 0x900) |= 0x1000000;
        return;
    case 3:
        if (StoryEvent_GetTrigger(event) != 3) {
            return;
        }
        if (SysWork_GetPlace() != 0x78) {
            return;
        }
        event->chapterScript = 0x00180300;
        Academy_ClosePlace(0x78);
        return;
    }
}

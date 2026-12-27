/* Chapter 40. */
#include "../game/system_work.h"

extern int SysWork_IsWeekday(void);
extern int SysWork_GetTimeSlot(void);
extern void SysWork_OpenPlace(int place);
extern int SysWork_GetPlace(void);
extern void Academy_ClosePlace(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter40(StoryRequest *event) {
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
        event->chapterScript = 0x00280100;
        SysWork_OpenPlace(0x7b);
        *(u32 *)((char *)system + 0x900) |= 0x1000000;
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) != 3) {
            return;
        }
        if (SysWork_GetPlace() != 0x7b) {
            return;
        }
        event->chapterScript = 0x00280200;
        Academy_ClosePlace(0x7b);
        SysWork_MarkStoryDay();
        *(u32 *)((char *)system + 0x900) &= ~0x1000000;
        break;
    }
}

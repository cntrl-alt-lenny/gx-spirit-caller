/* Chapter 25. */
#include "../game/system_work.h"

extern int SysWork_GetPartOfDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter25(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        switch (system->unk924) {
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetDuelist() != 1) {
                break;
            }
            if (SysWork_GetPartOfDay() != 2) {
                break;
            }
            event->chapterScript = 0x00190100;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            *(int *)(GetSystemWork() + 0x8f8) |= 0x1000;
            break;
        case 3:
            if (system->storyChosen != 0) {
                break;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x00190101;
                break;
            } else {
                event->chapterScript = 0x00190102;
                break;
            }
        case 2:
            event->chapterScript = 0x00190103;
            *(int *)(GetSystemWork() + 0x8f8) &= ~0x1000;
            break;
        }
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        event->chapterScript = 0x00190200;
        *(int *)((char *)system + 0x900) &= ~0x1000000;
        SysWork_MarkStoryDay();
        return;
    }
}

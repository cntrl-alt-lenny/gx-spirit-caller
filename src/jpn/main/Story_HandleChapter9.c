/* Chapter 9. */
#include "../game/system_work.h"

extern int SysWork_GetDay(void);
extern int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int Ov000_GetMenuChoice(void);

void Story_HandleChapter9(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int x;

    if (system->unk8d8 == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }

    switch (system->unk924) {
    case 0:
        break;
    case 1:
        system->unk924 = 4;
    case 4:
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
            return;
        }
        if (SysWork_GetPlace() != 0x6c) {
            return;
        }
        event->chapterScript = 0x00090100;
        x = *(int *)((char *)system + 0x8e0);
        x = (x & ~1) | 1;
        *(int *)((char *)system + 0x8e0) = x;
        break;
    case 3:
        if (Ov000_GetMenuChoice() == 2) {
            system->chapter = 0xa;
            system->part = 1;
            system->unk924 = 1;
            *(int *)((char *)system + 0x8e0) |= 4;
            break;
        }
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == 0) {
            event->chapterScript = 0x00090101;
        } else {
            event->chapterScript = 0x00090102;
        }
        break;
    case 2:
        event->chapterScript = 0x00090103;
        break;
    default:
        break;
    }
}

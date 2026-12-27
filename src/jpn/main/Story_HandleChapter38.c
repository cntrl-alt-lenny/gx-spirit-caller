/* Chapter 38. */
#include "../game/system_work.h"

extern int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(int place);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_MarkStoryDay(void);

void Story_HandleChapter38(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }

    switch (system->unk924) {
    case 1:
        system->unk924 = 4;
        /* fallthrough */
    case 4:
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 7) {
            return;
        }
        event->chapterScript = 0x00260100;
        *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
        return;
    case 3:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() != 0) {
            goto L_a18;
        }
        event->chapterScript = 0x00260104;
        if (system->keepStoryDay == 0) {
            system->unk924 -= 1;
        }
        SysWork_MarkStoryDay();
        SysWork_RemoveMapMark(7);
        return;
L_a18:
        event->chapterScript = 0x00260102;
        return;
    case 2:
        event->chapterScript = 0x00260103;
        if (system->keepStoryDay == 0) {
            system->part = 1;
            system->unk924 = 5;
        }
        if (system->keepStoryDay != 0) {
            return;
        }
        SysWork_SetPlace(0);
        return;
    }
}

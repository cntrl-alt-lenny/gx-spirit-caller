/* Chapter 37. */
#include "../game/system_work.h"

extern int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);
extern void SysWork_AddMapMark(int place);
extern void SysWork_MarkStoryDay(void);

void Story_HandleChapter37(StoryRequest *event) {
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
        if (StoryEvent_GetTrigger(event) != 5) {
            return;
        }
        if (SysWork_GetPlace() != 0x68) {
            return;
        }
        event->chapterScript = 0x00250100;
        *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
        return;
    case 3:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() != 0) {
            goto L_b;
        }
        event->chapterScript = 0x00250101;
        return;
L_b:
        event->chapterScript = 0x00250102;
        return;
    case 2:
        event->chapterScript = 0x00250103;
        SysWork_MarkStoryDay();
        SysWork_AddMapMark(7);
        return;
    }
}

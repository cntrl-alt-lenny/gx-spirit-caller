/* Chapter 20. */
#include "../game/system_work.h"

extern int SysWork_GetPartOfDay(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int place);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int place);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter20(StoryRequest *event) {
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
        system->unk924 = 5;
    case 5:
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        if (SysWork_GetPartOfDay() != 2) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 2)) {
            return;
        }
        event->chapterScript = 0x00140100;
        SysWork_AddMapMark(5);
        x = *(int *)((char *)system + 0x900);
        x |= 0x1000000;
        *(int *)((char *)system + 0x900) = x;
        break;
    case 4:
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 5) {
            return;
        }
        event->chapterScript = 0x00140101;
        x = *(int *)((char *)system + 0x8e0);
        x = (x & ~1) | 1;
        *(int *)((char *)system + 0x8e0) = x;
        break;
    case 3:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == 0) {
            event->chapterScript = 0x00140104;
            if (system->keepStoryDay == 0) {
                system->unk924 = system->unk924 - 1;
            }
            SysWork_MarkStoryDay();
            SysWork_RemoveMapMark(5);
            x = *(int *)((char *)system + 0x900);
            x &= ~0x1000000;
            *(int *)((char *)system + 0x900) = x;
        } else {
            event->chapterScript = 0x00140102;
        }
        break;
    case 2:
        event->chapterScript = 0x00140103;
        if (system->keepStoryDay == 0) {
            system->part = 1;
            system->unk924 = 5;
        }
        if (system->keepStoryDay != 0) {
            return;
        }
        SysWork_SetPlace(0);
        break;
    }
}

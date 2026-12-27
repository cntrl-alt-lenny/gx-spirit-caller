/* Chapter 22. */
#include "../game/system_work.h"

extern void Mail_SendSpecial(int index);
extern int SysWork_GetTimeSlot(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int place);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_MarkStoryDay(void);

void Story_HandleChapter22(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int state;
    int x;

    if (system->unk8d8 == 0) {
        return;
    }
    state = system->part;
    if (state != 1) {
        if (state == 2) {
            event->chapterScript = 0x00160200;
        }
        return;
    }
    switch (system->unk924) {
    case 0:
        break;
    case 1:
        system->unk924 = 4;
    case 4:
        if ((unsigned int)SysWork_GetDay() >= (unsigned int)(system->storyDay + 2)) {
            if (SysWork_GetTimeSlot() >= 5) {
                SysWork_AddMapMark(5);
            } else {
                SysWork_RemoveMapMark(5);
            }
            if (system->keepStoryDay == 0) {
                Mail_SendSpecial(9);
            }
        }
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 5) {
            return;
        }
        event->chapterScript = 0x00160100;
        x = *(int *)((char *)system + 0x8e0);
        x = (x & ~1) | 1;
        *(int *)((char *)system + 0x8e0) = x;
        break;
    case 3:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == 0) {
            event->chapterScript = 0x00160104;
            if (system->keepStoryDay == 0) {
                system->unk924 = system->unk924 - 1;
            }
            SysWork_MarkStoryDay();
            SysWork_RemoveMapMark(5);
        } else {
            event->chapterScript = 0x00160102;
        }
        break;
    case 2:
        event->chapterScript = 0x00160103;
        if (system->keepStoryDay == 0) {
            system->part = 1;
            system->unk924 = 5;
        }
        break;
    }
}

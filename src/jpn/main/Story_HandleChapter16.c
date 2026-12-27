/* Chapter 16. */
#include "../game/system_work.h"

extern unsigned short SysWork_GetDay(void);
extern int SysWork_GetWeekday(void);
/* The original caller consumes the result preserved by this forwarder. */
extern int SysWork_IsWeekday(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int place);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_MarkStoryDay(void);

void Story_HandleChapter16(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int x;

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        switch (system->unk924) {
        case 0:
            break;
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x65) {
                return;
            }
            if (SysWork_GetDuelist() != 1) {
                return;
            }
            event->chapterScript = 0x00100100;
            x = *(int *)((char *)system + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)((char *)system + 0x8e0) = x;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x00100104;
                if (system->keepStoryDay == 0) {
                    system->unk924 -= 1;
                }
                SysWork_MarkStoryDay();
                SysWork_RemoveMapMark(1);
            } else {
                event->chapterScript = 0x00100102;
            }
            break;
        case 2:
            event->chapterScript = 0x00100103;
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
        break;
    case 2:
        if (SysWork_GetDuelist() != 4) {
            return;
        }
        if (SysWork_GetPlace() != 0x6a) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
            return;
        }
        if (SysWork_GetWeekday() == 4) {
            return;
        }
        if (SysWork_GetWeekday() == 5) {
            return;
        }
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        event->chapterScript = 0x00100200;
        SysWork_MarkStoryDay();
        break;
    }
}

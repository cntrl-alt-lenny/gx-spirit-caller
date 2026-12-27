/* Chapter 41. */
#include "../game/system_work.h"

extern void Mail_SendSpecial(int index);
extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern void SysWork_SetMusic(unsigned int music);
extern void SysWork_ClearMusic(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern int SysWork_CheckFirstShip(void);
extern void SysWork_AddMapMark(int place);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter41(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_CheckFirstShip() == 0) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        if (SysWork_GetTimeSlot() != 0) {
            return;
        }
        event->chapterScript = 0x00290100;
        if (system->keepStoryDay != 0) {
            return;
        }
        Mail_SendSpecial(6);
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) != 5) {
            return;
        }
        event->chapterScript = 0x00290200;
        SysWork_MarkStoryDay();
        break;
    case 3:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if (SysWork_GetDay() < system->storyDay + 1) {
            return;
        }
        event->chapterScript = 0x00290300;
        *(int *)((char *)system + 0x900) |= 0x1000000;
        break;
    case 4:
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        event->chapterScript = 0x00290400;
        SysWork_AddMapMark(3);
        SysWork_SetMusic(0x14);
        break;
    case 5:
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 3) {
            return;
        }
        event->chapterScript = 0x00290500;
        SysWork_RemoveMapMark(3);
        SysWork_AddMapMark(2);
        SysWork_ClearMusic();
        break;
    case 6:
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 2) {
            return;
        }
        if (SysWork_GetPartOfDay() != 2) {
            return;
        }
        event->chapterScript = 0x00290600;
        SysWork_RemoveMapMark(2);
        break;
    case 7:
        switch (system->unk924) {
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPartOfDay() == 2) {
                char *s;

                SysWork_AddMapMark(6);
                s = GetSystemWork();
                *(int *)(s + 0x8f8) |= 0x1000;
            }
            if (SysWork_GetPartOfDay() != 2) {
                return;
            }
            if (SysWork_GetPlace() != 0x65) {
                return;
            }
            if (SysWork_GetDuelist() != 6) {
                return;
            }
            event->chapterScript = 0x00290700;
            system->storyChosen = 1;
            *(int *)((char *)system + 0x900) |= 0x1000000;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x00290701;
            } else {
                event->chapterScript = 0x00290702;
            }
            break;
            case 2: {
                char *s;

                event->chapterScript = 0x00290703;
                SysWork_MarkStoryDay();
                SysWork_RemoveMapMark(6);
                s = GetSystemWork();
                *(int *)(s + 0x8f8) &= ~0x1000;
                *(int *)((char *)system + 0x900) &= ~0x1000000;
            }
            break;
        }
        break;
    }
}

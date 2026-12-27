/* Chapter 19. */
#include "../game/system_work.h"

extern int SysWork_GetTimeSlot(void);
extern void SysWork_SetMusic(int music);
extern void SysWork_ClearMusic(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(int place);
extern int SysWork_GetDuelist(void);
extern void SysWork_MarkStoryDay(void);

void Story_HandleChapter19(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int state;
    int x;

    if (system->unk8d8 == 0) {
        return;
    }

    state = system->part;
    if (state == 1) {
        goto state1;
    }
    if (state == 2) {
        goto state2;
    }
    if (state == 3) {
        goto state3;
    }
    return;

state1:
    if (SysWork_IsWeekday() == 0) {
        return;
    }
    if (SysWork_GetTimeSlot() == 5) {
        event->chapterScript = 0x00130100;
    }
    return;

state2:
    event->chapterScript = 0x00130200;
    SysWork_SetMusic(0x13);
    x = *(int *)((char *)system + 0x900);
    x |= 0x1000000;
    *(int *)((char *)system + 0x900) = x;
    return;

state3:
    switch (system->unk924) {
    case 0:
        break;
    case 1:
        system->unk924 = 5;
    case 5:
        if (SysWork_GetDuelist() == 0xf) {
            event->chapterScript = 0x00130300;
        }
        break;
    case 4:
        event->chapterScript = 0x00130301;
        x = *(int *)((char *)system + 0x8e0);
        x = (x & ~1) | 1;
        *(int *)((char *)system + 0x8e0) = x;
        break;
    case 3:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() != 0) {
            goto nonzero;
        }
        event->chapterScript = 0x00130305;
        if (system->keepStoryDay == 0) {
            system->unk924 = system->unk924 - 1;
        }
        SysWork_MarkStoryDay();
        x = *(int *)((char *)system + 0x900);
        x &= ~0x1000000;
        *(int *)((char *)system + 0x900) = x;
        SysWork_ClearMusic();
        break;
nonzero:
        event->chapterScript = 0x00130303;
        break;
    case 2:
        event->chapterScript = 0x00130304;
        if (system->keepStoryDay == 0) {
            system->part = 3;
            system->unk924 = 6;
        }
        if (system->keepStoryDay != 0) {
            return;
        }
        SysWork_SetPlace(0);
        break;
    default:
        break;
    }
}

/* Chapter 43. */
#include "../game/system_work.h"

extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);
extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int place);
extern int SysWork_GetPlace(void);
extern void SysWork_ClearMusic(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_MarkStoryDay(void);
extern void SysWork_SetMusic(unsigned int music);

void Story_HandleChapter43(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int mode;
    int x;

    if (system->unk8d8 == 0) {
        return;
    }

    mode = system->part;
    if (mode == 1) {
        goto mode1;
    }
    if (mode == 2) {
        goto mode2;
    }
    if (mode == 3) {
        goto mode3;
    }
    return;

mode1:
    if (StoryEvent_GetTrigger(event) != 4) {
        return;
    }
    if (SysWork_GetPartOfDay() != 2) {
        return;
    }
    *(int *)((char *)system + 0x900) |= 0x1000000;
    event->chapterScript = 0x002b0100;
    return;

mode2:
    if (SysWork_GetDuelist() != 0x4a) {
        return;
    }
    event->chapterScript = 0x002b0200;
    SysWork_AddMapMark(6);
    *(int *)(GetSystemWork() + 0x8f8) |= 0x1000;
    SysWork_SetMusic(0x14);
    return;

mode3:
    switch (system->unk924) {
    case 0:
        break;
    case 1:
        system->unk924 = 4;
    case 4:
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 6) {
            return;
        }
        event->chapterScript = 0x002b0300;
        SysWork_ClearMusic();
        x = *(int *)((char *)system + 0x8e0);
        x = (x & ~1) | 1;
        *(int *)((char *)system + 0x8e0) = x;
        break;
    case 3:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() == 0) {
            event->chapterScript = 0x002b0301;
        } else {
            event->chapterScript = 0x002b0302;
        }
        break;
    case 2:
        event->chapterScript = 0x002b0303;
        SysWork_RemoveMapMark(6);
        SysWork_MarkStoryDay();
        *(int *)((char *)system + 0x900) &= ~0x1000000;
        *(int *)(GetSystemWork() + 0x8f8) &= ~0x1000;
        break;
    default:
        break;
    }
}

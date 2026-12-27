/* Chapter 31. */
#include "../game/system_work.h"

extern int SysWork_IsWeekday(void);
extern int SysWork_GetTimeSlot(void);
extern unsigned int Save_GetSchoolLevel(void);
extern unsigned short SysWork_GetDay(void);
extern int SysWork_GetPlace(void);
extern unsigned int SysWork_GetDuelResult(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);
extern void SysWork_OpenPlace(int place);
extern void Academy_ClosePlace(int place);
extern void SysWork_AddMapMark(int place);
extern void SysWork_MarkStoryDay(void);
extern void SysWork_SetMusic(unsigned int music);
extern void SysWork_ClearMusic(void);
extern void MapPlace_Open(int place);
extern void MapPlace_Close(int place);

void Story_HandleChapter31(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if ((int)Save_GetSchoolLevel() < 0x12) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        event->chapterScript = 0x001f0100;
        SysWork_OpenPlace(0x78);
        *(int *)((char *)system + 0x900) |= 0x1000000;
        return;
    case 2:
        if (StoryEvent_GetTrigger(event) != 3) {
            return;
        }
        if (SysWork_GetPlace() != 0x78) {
            return;
        }
        event->chapterScript = 0x001f0200;
        Academy_ClosePlace(0x78);
        SysWork_MarkStoryDay();
        *(int *)((char *)system + 0x900) &= ~0x1000000;
        return;
    case 3:
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        if (SysWork_GetTimeSlot() != 0) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() >= (unsigned int)(system->storyDay + 1)) {
            event->chapterScript = 0x001f0300;
        }
        return;
    case 4:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        event->chapterScript = 0x001f0400;
        *(int *)((char *)system + 0x900) |= 0x1000000;
        SysWork_SetMusic(0x13);
        MapPlace_Open(0xc);
        return;
    case 5:
        if (SysWork_GetPlace() != 0x71) {
            return;
        }
        event->chapterScript = 0x001f0500;
        SysWork_ClearMusic();
        return;
    case 6:
        switch (system->unk924) {
        case 1:
            system->unk924 = 6;
        case 6:
            event->chapterScript = 0x001f0600;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            return;
        case 5:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x001f0601;
                return;
            } else {
                event->chapterScript = 0x001f0602;
                return;
            }
        case 4:
            event->chapterScript = 0x001f0603;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x001f0604;
                return;
            } else {
                event->chapterScript = 0x001f0605;
                return;
            }
        case 2:
            event->chapterScript = 0x001f0606;
            *(int *)((char *)system + 0x900) &= ~0x1000000;
            SysWork_MarkStoryDay();
            MapPlace_Close(0xc);
            return;
        }
        break;
    case 7:
        switch (system->unk924) {
        case 1:
            system->unk924 = 3;
        case 3:
            if (SysWork_IsWeekday() == 0) {
                return;
            }
            if (SysWork_GetTimeSlot() != 5) {
                return;
            }
            event->chapterScript = 0x001f0700;
            SysWork_OpenPlace(0x78);
            *(int *)((char *)system + 0x900) |= 0x1000000;
            return;
        case 2:
            if (StoryEvent_GetTrigger(event) != 3) {
                return;
            }
            if (SysWork_GetPlace() != 0x78) {
                return;
            }
            event->chapterScript = 0x001f0701;
            SysWork_AddMapMark(4);
            Academy_ClosePlace(0x78);
            *(int *)((char *)system + 0x900) &= ~0x1000000;
            return;
        }
        return;
    }
}

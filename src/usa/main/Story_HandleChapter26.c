/* Chapter 26. */
#include "../game/system_work.h"

extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern void SysWork_SetMusic(unsigned int music);
extern void SysWork_ClearMusic(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_OpenPlace(int place);
extern void Academy_ClosePlace(int place);
extern void SysWork_AddMapMark(int place);
extern void SysWork_RemoveMapMark(int place);
extern void MapPlace_Open(int place);
extern void MapPlace_Close(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter26(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 2)) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        event->chapterScript = 0x001a0100;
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
        event->chapterScript = 0x001a0200;
        Academy_ClosePlace(0x78);
        SysWork_SetMusic(0x13);
        return;
    case 3:
        if (SysWork_GetPartOfDay() == 2) {
            SysWork_AddMapMark(1);
        } else {
            SysWork_RemoveMapMark(1);
        }
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 1) {
            return;
        }
        if (SysWork_GetPartOfDay() != 2) {
            return;
        }
        event->chapterScript = 0x001a0300;
        SysWork_RemoveMapMark(1);
        SysWork_MarkStoryDay();
        *(int *)((char *)system + 0x900) &= ~0x1000000;
        SysWork_ClearMusic();
        MapPlace_Open(8);
        return;
    case 4:
        switch (system->unk924) {
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x6d) {
                return;
            }
            if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
                return;
            }
            if (SysWork_GetPartOfDay() != 2) {
                return;
            }
            event->chapterScript = 0x001a0400;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x001a0401;
                return;
            } else {
                event->chapterScript = 0x001a0402;
                return;
            }
            return;
        case 2:
            event->chapterScript = 0x001a0403;
            SysWork_MarkStoryDay();
            MapPlace_Close(8);
            return;
        }
        return;
    }
}

/* Chapter 17. */
#include "../game/system_work.h"

extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern void SysWork_SetMusic(unsigned int music);
extern void SysWork_ClearMusic(void);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void MapPlace_Open(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter17(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int x;

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 0:
        break;
    case 1:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
            return;
        }
        event->chapterScript = 0x00110100;
        *(int *)((char *)system + 0x900) |= 0x1000000;
        break;
    case 2:
        if (SysWork_GetPartOfDay() != 2) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        event->chapterScript = 0x00110200;
        MapPlace_Open(4);
        SysWork_SetMusic(0x13);
        break;
    case 3:
        switch (system->unk924) {
        case 0:
            break;
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x69) {
                return;
            }
            event->chapterScript = 0x00110300;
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
                event->chapterScript = 0x00110301;
            } else {
                event->chapterScript = 0x00110302;
            }
            break;
        case 2:
            event->chapterScript = 0x00110303;
            SysWork_MarkStoryDay();
            *(int *)((char *)system + 0x900) &= ~0x1000000;
            break;
        }
        break;
    case 4:
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
            return;
        }
        if (SysWork_GetTimeSlot() == 5) {
            event->chapterScript = 0x00110400;
        }
        break;
    }
}

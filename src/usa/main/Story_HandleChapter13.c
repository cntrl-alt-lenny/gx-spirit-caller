/* Chapter 13. */
#include "../game/system_work.h"

extern int SysWork_GetPartOfDay(void);
extern void SysWork_SetMusic(unsigned int music);
extern void SysWork_ClearMusic(void);
extern unsigned short SysWork_GetDay(void);
extern int SysWork_GetWeekday();
extern unsigned int Save_GetSchoolLevel(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void MapPlace_Open(int place);
extern void MapPlace_Close(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter13(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 0:
        break;
    case 1:
        if ((int)Save_GetSchoolLevel() < 9) {
            return;
        }
        if (SysWork_GetPartOfDay() != 2) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        if (SysWork_GetWeekday() == 6 || SysWork_GetWeekday() == 0 || SysWork_GetWeekday() == 1 ||
            SysWork_GetWeekday() == 2) {
            event->chapterScript = 0xd0100;
            *(unsigned int *)((char *)system + 0x900) |= 0x1000000;
        }
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) != 5) {
            return;
        }
        event->chapterScript = 0xd0200;
        SysWork_MarkStoryDay();
        *(unsigned int *)((char *)system + 0x900) &= ~0x1000000;
        break;
    case 3:
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
            return;
        }
        if (SysWork_GetPartOfDay() != 2) {
            return;
        }
        event->chapterScript = 0xd0300;
        *(unsigned int *)((char *)system + 0x900) |= 0x1000000;
        SysWork_SetMusic(0x13);
        MapPlace_Open(0xc);
        break;
    case 4:
        if (SysWork_GetPlace() != 0x71) {
            return;
        }
        event->chapterScript = 0xd0400;
        SysWork_ClearMusic();
        break;
    case 5:
        switch (system->unk924) {
        case 0:
            break;
        case 1:
            system->unk924 = 4;
        case 4:
            event->chapterScript = 0xd0500;
            *(unsigned int *)((char *)system + 0x8e0) = (*(unsigned int *)((char *)system + 0x8e0) &
                ~1) | 1;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0xd0501;
            } else {
                event->chapterScript = 0xd0502;
                if (system->keepStoryDay == 0) {
                    system->part = 5;
                    system->unk924 = 5;
                }
            }
            break;
        case 2:
            event->chapterScript = 0xd0503;
            SysWork_MarkStoryDay();
            *(unsigned int *)((char *)system + 0x900) &= ~0x1000000;
            MapPlace_Close(0xc);
            break;
        }
        break;
    }
}

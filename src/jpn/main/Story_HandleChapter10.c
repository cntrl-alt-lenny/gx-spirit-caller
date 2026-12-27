/* Chapter 10. */
#include "../game/system_work.h"

extern int SysWork_GetTimeSlot(void);
extern void SysWork_SetMusic(unsigned int music);
extern void SysWork_ClearMusic(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter10(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 0:
        break;
    case 1:
        if (SysWork_GetTimeSlot() != 0) {
            return;
        }
        if (StoryEvent_GetTrigger(event) == 4) {
            event->chapterScript = 0xa0100;
        }
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) == 5) {
            event->chapterScript = 0xa0200;
        }
        break;
    case 3:
        if (SysWork_GetPlace() == 0x67) {
            event->chapterScript = 0xa0300;
        }
        break;
    case 4:
        event->chapterScript = 0xa0400;
        SysWork_SetMusic(0x13);
        break;
    case 5:
        event->chapterScript = 0xa0500;
        *(unsigned int *)((char *)system + 0x900) |= 0x1000000;
        break;
    case 6:
        switch (system->unk924) {
        case 0:
            break;
        case 1:
            system->unk924 = 5;
        case 5:
            if (SysWork_GetDuelist() != 0x2d) {
                return;
            }
            event->chapterScript = 0xa0600;
            SysWork_ClearMusic();
            *(unsigned int *)((char *)system + 0x8e0) = (*(unsigned int *)((char *)system + 0x8e0) &
                ~1) | 1;
            break;
        case 4:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0xa0601;
                if (system->keepStoryDay == 0) {
                    --system->unk924;
                }
            } else {
                event->chapterScript = 0xa0602;
            }
            break;
        case 3:
            if (StoryEvent_GetTrigger(event) != 4) {
                return;
            }
            event->chapterScript = 0xa0603;
            if (system->keepStoryDay == 0) {
                system->part = 5;
                system->unk924 = 1;
            }
            break;
        case 2:
            event->chapterScript = 0xa0604;
            *(unsigned int *)((char *)system + 0x900) &= ~0x1000000;
            break;
        }
        break;
    case 7:
        event->chapterScript = 0xa0700;
        SysWork_MarkStoryDay();
        break;
    }
}

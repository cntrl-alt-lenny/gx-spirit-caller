/* Chapter 4. */
#include "../game/system_work.h"

extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_IsMondayToThursday(void);
extern void SysWork_SetMusic(unsigned int music);
extern void SysWork_ClearMusic(void);
extern int Duelist_GetRecord(int duelist, int result);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter4(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (Duelist_GetRecord(13, 0) <= 0) {
            return;
        }
        if (Duelist_GetRecord(14, 0) <= 0) {
            return;
        }
        if (SysWork_IsMondayToThursday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() == 5) {
            event->chapterScript = 0x40100;
        }
        return;
    case 2:
        event->chapterScript = 0x40200;
        return;
    case 3:
        event->chapterScript = 0x40300;
        return;
    case 4:
        event->chapterScript = 0x40400;
        return;
    case 5:
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        if (SysWork_GetPartOfDay() != 2) {
            return;
        }
        *(unsigned int *)((char *)system + 0x900) |= 0x1000000;
        event->chapterScript = 0x40500;
        SysWork_SetMusic(19);
        return;
    case 6:
        if (SysWork_GetDuelist() == 0x42) {
            event->chapterScript = 0x40600;
        }
        return;
    case 7:
        switch (system->unk924) {
        case 0:
            break;
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetDuelist() != 0x40) {
                return;
            }
            event->chapterScript = 0x40700;
            SysWork_ClearMusic();
            *(unsigned int *)((char *)system + 0x8e0) = (*(unsigned int *)((char *)system + 0x8e0) &
                ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x40701;
                return;
            } else {
                event->chapterScript = 0x40702;
                return;
            }
            return;
        case 2:
            event->chapterScript = 0x40703;
            *(unsigned int *)((char *)system + 0x900) &= ~0x1000000;
            return;
        }
        break;
    case 8:
        if (StoryEvent_GetTrigger(event) == 4) {
            event->chapterScript = 0x40800;
        }
        return;
    case 9:
        if (SysWork_IsWeekday() == 0) {
            return;
        }
        if (SysWork_GetTimeSlot() != 5) {
            return;
        }
        event->chapterScript = 0x40900;
        SysWork_MarkStoryDay();
        return;
    }
}

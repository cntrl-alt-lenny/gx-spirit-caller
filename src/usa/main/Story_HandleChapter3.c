/* Chapter 3. */
#include "../game/system_work.h"

extern int SysWork_GetPartOfDay(void);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern int SysWork_IsMondayToThursday(void);
extern unsigned int Save_GetSchoolLevel(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter3(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 0:
        break;
    case 1:
        switch (system->unk924) {
        case 1:
            system->unk924 = 3;
        case 3:
            if (SysWork_IsWeekday() != 0) {
                if (StoryEvent_GetTrigger(event) == 4) {
                    if (SysWork_GetTimeSlot() == 0) {
                        event->chapterScript = 0x30100;
                    }
                }
            }
            break;
        case 2:
            if (StoryEvent_GetTrigger(event) == 5) {
                event->chapterScript = 0x30101;
            }
            break;
        }
        break;
    case 2:
        if (SysWork_GetPlace() == 0x6a) {
            if (SysWork_GetDuelist() == 4) {
                event->chapterScript = 0x30200;
            }
        }
        break;
    case 3:
        switch (system->unk924) {
        case 1:
            system->unk924 = 3;
        case 3:
            if ((int)Save_GetSchoolLevel() >= 4) {
                if (SysWork_GetPartOfDay() == 2) {
                    if (StoryEvent_GetTrigger(event) == 8) {
                        event->chapterScript = 0x30300;
                        system->storyChosen = 1;
                    }
                }
            }
            break;
        case 2:
            if (system->storyChosen == 0) {
                if (SysWork_GetDuelResult() == 0) {
                    event->chapterScript = 0x30301;
                } else {
                    event->chapterScript = 0x30302;
                }
            }
            break;
        }
        break;
    case 4:
        if (StoryEvent_GetTrigger(event) == 4) {
            if (SysWork_GetTimeSlot() == 0) {
                if (SysWork_IsMondayToThursday() != 0) {
                    event->chapterScript = 0x30400;
                }
            }
        }
        break;
    case 5:
        if (StoryEvent_GetTrigger(event) == 5) {
            event->chapterScript = 0x30500;
        }
        break;
    case 6:
        event->chapterScript = 0x30600;
        break;
    }
}

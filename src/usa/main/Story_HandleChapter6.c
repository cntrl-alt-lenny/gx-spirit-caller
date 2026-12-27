/* Chapter 6. */
#include "../game/system_work.h"

extern int SysWork_GetPartOfDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);
extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void SysWork_SetPlace(unsigned int place);
extern void SysWork_MarkStoryDay(void);
extern void Mail_SendSpecial(int index);

void Story_HandleChapter6(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_GetPartOfDay() != 2) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 1)) {
            return;
        }
        *(unsigned int *)((char *)system + 0x900) |= 0x1000000;
        event->chapterScript = 0x60100;
        if (system->keepStoryDay != 0) {
            return;
        }
        Mail_SendSpecial(11);
        return;
    case 2:
        switch (system->unk924) {
        case 0:
            break;
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x6b) {
                return;
            }
            event->chapterScript = 0x60200;
            *(unsigned int *)((char *)system + 0x8e0) = (*(unsigned int *)((char *)system + 0x8e0) &
                ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x60204;
                if (system->keepStoryDay == 0) {
                    --system->unk924;
                }
                SysWork_MarkStoryDay();
                *(unsigned int *)((char *)system + 0x900) &= ~0x1000000;
            } else {
                event->chapterScript = 0x60202;
            }
            return;
        case 2:
            event->chapterScript = 0x60203;
            if (system->keepStoryDay == 0) {
                system->part = 2;
                system->unk924 = 5;
            }
            if (system->keepStoryDay != 0) {
                return;
            }
            SysWork_SetPlace(0);
            return;
        }
        break;
    case 3:
        if (StoryEvent_GetTrigger(event) == 4) {
            event->chapterScript = 0x60205;
        }
        return;
    }
}

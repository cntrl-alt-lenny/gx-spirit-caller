/* Chapter 15. */
#include "../game/system_work.h"

extern unsigned short SysWork_GetDay(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int place);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter15(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int x;

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        switch (system->unk924) {
        case 0:
            break;
        case 1:
            if ((unsigned int)SysWork_GetDay() >= (unsigned int)(system->storyDay + 3)) {
                SysWork_AddMapMark(2);
            }
        case 4:
            if (SysWork_GetPlace() != 0x65) {
                return;
            }
            if (SysWork_GetDuelist() != 2) {
                return;
            }
            SysWork_RemoveMapMark(2);
            event->chapterScript = 0xf0100;
            if (system->keepStoryDay == 0) {
                system->part = 1;
                system->unk924 = 4;
            }
            x = *(int *)((char *)system + 0x8e0);
            x = (x & ~1) | 1;
            *(int *)((char *)system + 0x8e0) = x;
            break;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0xf0101;
            } else {
                event->chapterScript = 0xf0102;
            }
            break;
        case 2:
            event->chapterScript = 0xf0103;
            SysWork_MarkStoryDay();
            break;
        }
        break;
    case 2:
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 3)) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        event->chapterScript = 0xf0200;
        SysWork_AddMapMark(1);
        break;
    }
}

/* Chapter 5. */
#include "../game/system_work.h"

extern int SysWork_GetPartOfDay(void);
extern void SysWork_SetMusic(unsigned int music);
extern void SysWork_ClearMusic(void);
extern unsigned short SysWork_GetDay(void);
extern int Duelist_GetRecord(int duelist, int result);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int place);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int place);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter5(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if ((unsigned int)SysWork_GetDay() < (unsigned int)(system->storyDay + 3)) {
            return;
        }
        if (Duelist_GetRecord(0x42, 0) < 2) {
            return;
        }
        if (Duelist_GetRecord(0x41, 0) < 2) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        if (SysWork_GetPartOfDay() != 2) {
            return;
        }
        SysWork_AddMapMark(1);
        event->chapterScript = 0x50100;
        *(unsigned int *)((char *)system + 0x900) |= 0x1000000;
        SysWork_SetMusic(19);
        return;
    case 2:
        switch (system->unk924) {
        case 0:
            break;
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x65) {
                return;
            }
            if (SysWork_GetDuelist() != 1) {
                return;
            }
            event->chapterScript = 0x50200;
            SysWork_ClearMusic();
            *(unsigned int *)((char *)system + 0x8e0) = (*(unsigned int *)((char *)system + 0x8e0) &
                ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x50204;
                if (system->keepStoryDay == 0) {
                    --system->unk924;
                }
                SysWork_MarkStoryDay();
                *(unsigned int *)((char *)system + 0x900) &= ~0x1000000;
                SysWork_RemoveMapMark(1);
            } else {
                event->chapterScript = 0x50202;
            }
            return;
        case 2:
            event->chapterScript = 0x50203;
            if (system->keepStoryDay == 0) {
                system->part = 2;
                system->unk924 = 5;
            }
            if (system->keepStoryDay == 0) {
                SysWork_SetPlace(0);
            }
            SysWork_SetMusic(19);
            return;
        }
        break;
    case 3:
        event->chapterScript = 0x50300;
        return;
    case 4:
        if (Duelist_GetRecord(8, 0) < 2) {
            return;
        }
        if (Duelist_GetRecord(9, 0) < 2) {
            return;
        }
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        event->chapterScript = 0x50400;
        SysWork_MarkStoryDay();
        return;
    }
}

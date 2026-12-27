/* Chapter 32. */
#include "../game/system_work.h"

extern void SysWork_SetMusic(unsigned int music);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void SysWork_SetDuelist(int duelist);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int place);
extern void SysWork_RemoveMapMark(int place);
extern void MapPlace_Open(int place);
extern void SysWork_MarkStoryDay(void);

void Story_HandleChapter32(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 4) {
            return;
        }
        SysWork_RemoveMapMark(4);
        SysWork_AddMapMark(2);
        event->chapterScript = 0x00200100;
        return;
    case 2:
        switch (system->unk924) {
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x65) {
                return;
            }
            if (SysWork_GetDuelist() != 2) {
                return;
            }
            event->chapterScript = 0x00200200;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            *(int *)((char *)system + 0x900) |= 0x1000000;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x00200204;
                if (system->keepStoryDay == 0) {
                    --system->unk924;
                }
                SysWork_MarkStoryDay();
                return;
            } else {
                event->chapterScript = 0x00200202;
                return;
            }
        case 2:
            event->chapterScript = 0x00200203;
            if (system->keepStoryDay == 0) {
                system->part = 2;
                system->unk924 = 5;
            }
            SysWork_SetDuelist(0);
            return;
        }
        break;
    case 3:
        switch (system->unk924) {
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x65) {
                return;
            }
            if (SysWork_GetDuelist() != 2) {
                return;
            }
            event->chapterScript = 0x00200300;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x00200304;
                MapPlace_Open(0xb);
                SysWork_RemoveMapMark(2);
                if (system->keepStoryDay == 0) {
                    --system->unk924;
                }
                SysWork_SetMusic(0x14);
                return;
            } else {
                event->chapterScript = 0x00200302;
                return;
            }
        case 2:
            event->chapterScript = 0x00200303;
            if (system->keepStoryDay != 0) {
                return;
            }
            system->part = 3;
            system->unk924 = 5;
            return;
        }
        return;
    }
}

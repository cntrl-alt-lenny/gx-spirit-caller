/* Chapter 33. */
#include "../game/system_work.h"

extern void *func_0201725c(void);
extern void SysWork_ClearMusic(void);
extern unsigned int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(unsigned int place);
extern int SysWork_GetPlace(void);
extern void MapPlace_Close(int place);
extern void SysWork_MarkStoryDay(void);

void Story_HandleChapter33(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (SysWork_GetPlace() != 0x70) {
            return;
        }
        event->chapterScript = 0x00210100;
        if (system->keepStoryDay == 0) {
            SysWork_SetPlace(0);
        }
        SysWork_ClearMusic();
        return;
    case 2:
        switch (system->unk924) {
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x70) {
                return;
            }
            event->chapterScript = 0x00210200;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                if (func_0201725c() != 0) {
                    event->chapterScript = 0x00210201;
                    return;
                }
                event->chapterScript = 0x00210204;
                if (system->keepStoryDay != 0) {
                    return;
                }
                system->part = 2;
                system->unk924 = 6;
                return;
            } else {
                event->chapterScript = 0x00210202;
                return;
            }
        case 5:
            event->chapterScript = 0x00210205;
            return;
        case 2:
            event->chapterScript = 0x00210203;
            if (system->keepStoryDay != 0) {
                return;
            }
            SysWork_SetPlace(0);
            return;
        }
        break;
    case 3:
        switch (system->unk924) {
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x70) {
                return;
            }
            event->chapterScript = 0x00210300;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                if (func_0201725c() != 0) {
                    event->chapterScript = 0x00210301;
                    return;
                }
                event->chapterScript = 0x00210304;
                if (system->keepStoryDay != 0) {
                    return;
                }
                system->part = 3;
                system->unk924 = 6;
                return;
            } else {
                event->chapterScript = 0x00210302;
                return;
            }
        case 5:
            event->chapterScript = 0x00210205;
            return;
        case 2:
            event->chapterScript = 0x00210303;
            if (system->keepStoryDay != 0) {
                return;
            }
            SysWork_SetPlace(0);
            return;
        }
        break;
    case 4:
        switch (system->unk924) {
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x70) {
                return;
            }
            event->chapterScript = 0x00210400;
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                if (func_0201725c() != 0) {
                    event->chapterScript = 0x00210401;
                    return;
                }
                event->chapterScript = 0x00210404;
                if (system->keepStoryDay != 0) {
                    return;
                }
                system->part = 4;
                system->unk924 = 6;
                return;
            } else {
                event->chapterScript = 0x00210402;
                return;
            }
        case 5:
            event->chapterScript = 0x00210205;
            return;
        case 2:
            event->chapterScript = 0x00210403;
            SysWork_MarkStoryDay();
            *(int *)((char *)system + 0x900) &= ~0x1000000;
            MapPlace_Close(0xb);
            return;
        }
        break;
    }
}

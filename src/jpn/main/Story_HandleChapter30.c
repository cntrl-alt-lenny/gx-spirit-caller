/* Chapter 30. */
#include "../game/system_work.h"

extern void SysWork_SetMusic(unsigned int music);
extern void SysWork_ClearMusic(void);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void Academy_ClosePlace(int place);
extern void MapPlace_Open(int place);
extern void MapPlace_Close(int place);
extern void SysWork_MarkStoryDay(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter30(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    switch (system->part) {
    case 1:
        if (StoryEvent_GetTrigger(event) != 3) {
            return;
        }
        if (SysWork_GetPlace() != 0x7a) {
            return;
        }
        event->chapterScript = 0x001e0100;
        Academy_ClosePlace(0x7a);
        return;
    case 2:
        if (StoryEvent_GetTrigger(event) == 4) {
            event->chapterScript = 0x001e0200;
        }
        return;
    case 3:
        event->chapterScript = 0x001e0300;
        *(int *)((char *)system + 0x900) |= 0x1000000;
        SysWork_SetMusic(0x14);
        MapPlace_Open(0xc);
        return;
    case 4:
        switch (system->unk924) {
        case 1:
            system->unk924 = 4;
        case 4:
            if (SysWork_GetPlace() != 0x71) {
                return;
            }
            event->chapterScript = 0x001e0400;
            SysWork_ClearMusic();
            *(int *)((char *)system + 0x8e0) = (*(int *)((char *)system + 0x8e0) & ~1) | 1;
            return;
        case 3:
            if (system->storyChosen != 0) {
                return;
            }
            if (SysWork_GetDuelResult() == 0) {
                event->chapterScript = 0x001e0401;
                return;
            } else {
                event->chapterScript = 0x001e0402;
                return;
            }
            return;
        case 2:
            event->chapterScript = 0x001e0403;
            *(int *)((char *)system + 0x900) &= ~0x1000000;
            SysWork_MarkStoryDay();
            MapPlace_Close(0xc);
            return;
        }
        return;
    }
}

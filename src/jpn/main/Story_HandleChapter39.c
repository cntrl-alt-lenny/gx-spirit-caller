/* Chapter 39. */
#include "../game/system_work.h"

extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int place);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_SetMusic(int music);
extern void SysWork_ClearMusic(void);
extern unsigned int StoryEvent_GetTrigger(StoryRequest *event);

void Story_HandleChapter39(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int x;

    if (system->unk8d8 == 0) {
        return;
    }

    switch (system->part) {
    case 1:
        if (SysWork_GetPlace() != 0x66) {
            return;
        }
        event->chapterScript = 0x00270100;
        x = *(int *)((char *)system + 0x900);
        x |= 0x1000000;
        *(int *)((char *)system + 0x900) = x;
        break;
    case 2:
        if (StoryEvent_GetTrigger(event) != 4) {
            return;
        }
        event->chapterScript = 0x00270200;
        SysWork_AddMapMark(2);
        SysWork_SetMusic(0x13);
        break;
    case 3:
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 2) {
            return;
        }
        event->chapterScript = 0x00270300;
        SysWork_RemoveMapMark(2);
        x = *(int *)((char *)system + 0x900);
        x &= ~0x1000000;
        *(int *)((char *)system + 0x900) = x;
        SysWork_ClearMusic();
        break;
    default:
        break;
    }
}

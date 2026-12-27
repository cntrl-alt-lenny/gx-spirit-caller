/* Chapter 18. */
#include "../game/system_work.h"

extern void Mail_SendSpecial(int index);
extern int SysWork_GetTimeSlot(void);
extern int SysWork_IsWeekday(void);
extern int Save_GetSchoolLevel(void);
extern int Duelist_GetRecord(int duelist, int result);
extern int SysWork_GetDuelResult(void);
extern void SysWork_SetPlace(int place);
extern int SysWork_GetPlace(void);
extern int SysWork_GetDuelist(void);
extern void SysWork_AddMapMark(int place);
extern void SysWork_RemoveMapMark(int place);
extern void SysWork_MarkStoryDay(void);

void Story_HandleChapter18(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int x;

    if (system->unk8d8 == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }

    switch (system->unk924) {
    case 0:
        break;
    case 1:
        system->unk924 = 4;
    case 4:
        if (Save_GetSchoolLevel() >= 0xb &&
            Duelist_GetRecord(0xf, 0) >= 1 &&
            SysWork_IsWeekday() != 0 &&
            SysWork_GetTimeSlot() >= 5) {
            SysWork_AddMapMark(7);
            if (system->keepStoryDay == 0) {
                Mail_SendSpecial(8);
            }
        } else {
            SysWork_RemoveMapMark(7);
        }
        if (SysWork_GetPlace() != 0x65) {
            return;
        }
        if (SysWork_GetDuelist() != 7) {
            return;
        }
        event->chapterScript = 0x00120100;
        x = *(int *)((char *)system + 0x8e0);
        x = (x & ~1) | 1;
        *(int *)((char *)system + 0x8e0) = x;
        break;
    case 3:
        if (system->storyChosen != 0) {
            return;
        }
        if (SysWork_GetDuelResult() != 0) {
            goto nonzero;
        }
        event->chapterScript = 0x00120104;
        if (system->keepStoryDay == 0) {
            system->unk924 = system->unk924 - 1;
        }
        SysWork_MarkStoryDay();
        SysWork_RemoveMapMark(7);
        break;
nonzero:
        event->chapterScript = 0x00120102;
        break;
    case 2:
        event->chapterScript = 0x00120103;
        if (system->keepStoryDay == 0) {
            system->part = 1;
            system->unk924 = 5;
        }
        if (system->keepStoryDay != 0) {
            return;
        }
        SysWork_SetPlace(0);
        break;
    default:
        break;
    }
}

/* Chapter 12. */
#include "../game/system_work.h"

extern int SysWork_GetDuelist(void);
extern void SysWork_MarkStoryDay(void);

void Story_HandleChapter12(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (system->unk8d8 == 0) {
        return;
    }
    if (system->part != 1) {
        return;
    }
    if (SysWork_GetDuelist() != 3) {
        return;
    }
    event->chapterScript = 0xc0100;
    SysWork_MarkStoryDay();
}

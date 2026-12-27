#include "../game/system_work.h"

extern void *Ov000_LoadChapterScript(int number);
extern void Story_Advance(unsigned int parts);

void Story_StartChapterScript(void) {
    SavedSystem *system = SAVED_SYSTEM();

    system->event.script = Ov000_LoadChapterScript(system->event.chapterScript);
    Story_Advance(1);
}

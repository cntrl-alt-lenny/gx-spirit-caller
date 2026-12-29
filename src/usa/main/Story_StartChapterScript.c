#include "../game/story_chapters.h"
#include "../game/story_events.h"
#include "../game/system_work.h"

extern void *Ov000_LoadChapterScript(int number);

void Story_StartChapterScript(void) {
    SavedSystem *system = SAVED_SYSTEM();

    system->event.script = Ov000_LoadChapterScript(system->event.chapterScript);
    Story_Advance(1);
}

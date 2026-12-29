#include "../game/story_paths.h"
#include "../game/story_events.h"
#include "../game/system_work.h"

extern void *Ov000_LoadScriptByName(const char *name);

int Story_LoadGoHomeScript(void) {
    SavedSystem *system = SAVED_SYSTEM();

    system->event.script = Ov000_LoadScriptByName(gStoryGoHomeScriptName);
    return 1;
}

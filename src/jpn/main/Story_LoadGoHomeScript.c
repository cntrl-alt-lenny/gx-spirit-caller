#include "../game/system_work.h"

extern void *Ov000_LoadScriptByName(const char *name);
extern char data_020c5c04[];

int Story_LoadGoHomeScript(void) {
    SavedSystem *system = SAVED_SYSTEM();

    system->event.script = Ov000_LoadScriptByName(data_020c5c04);
    return 1;
}

#include "../game/system_work.h"

extern void *Ov000_LoadScriptByName(const char *name);
extern char data_020c5c14[];
extern char data_020c5c28[];
extern char data_020c5c40[];
extern char data_020c5c58[];
extern char data_020c5c6c[];
extern char data_020c5c80[];
extern char data_020c5c98[];

int Story_LoadGoToScript(int flags, int secondPart) {
    SavedSystem *system;

    system = SAVED_SYSTEM();
    if (flags & STORY_GO_SCHOOL) {
        system->event.script = Ov000_LoadScriptByName(data_020c5c14);
    } else if (flags & STORY_GO_SCHOOL_R) {
        if (secondPart) {
            system->event.script = Ov000_LoadScriptByName(data_020c5c28);
        } else {
            system->event.script = Ov000_LoadScriptByName(data_020c5c40);
        }
        system->scriptStep = STORY_TRAVEL_NEXT;
    } else if (flags & STORY_GO_TEST) {
        if (secondPart) {
            system->event.script = Ov000_LoadScriptByName(data_020c5c58);
        } else {
            system->event.script = Ov000_LoadScriptByName(data_020c5c6c);
        }
        system->scriptStep = STORY_TEST_NEXT;
    } else if (flags & STORY_GO_TEST_R) {
        if (secondPart) {
            system->event.script = Ov000_LoadScriptByName(data_020c5c80);
            system->scriptStep = STORY_TEST_NEXT;
        } else {
            system->event.script = Ov000_LoadScriptByName(data_020c5c98);
            system->scriptStep = STORY_TRAVEL_NEXT;
        }
    }

    return 1;
}

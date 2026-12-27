#include "game/system_work.h"

extern void *Ov000_LoadScriptByName(const char *name);
extern char data_020c5cf4[];
extern char data_020c5d08[];
extern char data_020c5d20[];
extern char data_020c5d38[];
extern char data_020c5d4c[];
extern char data_020c5d60[];
extern char data_020c5d78[];

int Story_LoadGoToScript(int flags, int secondPart) {
    SavedSystem *system;

    system = SAVED_SYSTEM();
    if (flags & STORY_GO_SCHOOL) {
        system->event.script = Ov000_LoadScriptByName(data_020c5cf4);
    } else if (flags & STORY_GO_SCHOOL_R) {
        if (secondPart) {
            system->event.script = Ov000_LoadScriptByName(data_020c5d08);
        } else {
            system->event.script = Ov000_LoadScriptByName(data_020c5d20);
        }
        system->scriptStep = STORY_TRAVEL_NEXT;
    } else if (flags & STORY_GO_TEST) {
        if (secondPart) {
            system->event.script = Ov000_LoadScriptByName(data_020c5d38);
        } else {
            system->event.script = Ov000_LoadScriptByName(data_020c5d4c);
        }
        system->scriptStep = STORY_TEST_NEXT;
    } else if (flags & STORY_GO_TEST_R) {
        if (secondPart) {
            system->event.script = Ov000_LoadScriptByName(data_020c5d60);
            system->scriptStep = STORY_TEST_NEXT;
        } else {
            system->event.script = Ov000_LoadScriptByName(data_020c5d78);
            system->scriptStep = STORY_TRAVEL_NEXT;
        }
    }

    return 1;
}

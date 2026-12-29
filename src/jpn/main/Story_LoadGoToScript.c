#include "../game/story_events.h"
#include "../game/system_work.h"

extern void *Ov000_LoadScriptByName(const char *name);
extern char gStoryGoToSchoolScriptName[];
extern char gGoToSchoolR1ScriptName[];
extern char gStoryGoSchoolR0ScriptName[];
extern char gGoToTestPart2ScriptName[];
extern char gGoToTest0ScriptName[];
extern char gGoToTestRPart2ScriptName[];
extern char gStoryGoToTestRFirstScriptName[];

int Story_LoadGoToScript(int flags, int secondPart) {
    SavedSystem *system;

    system = SAVED_SYSTEM();
    if (flags & STORY_GO_SCHOOL) {
        system->event.script = Ov000_LoadScriptByName(gStoryGoToSchoolScriptName);
    } else if (flags & STORY_GO_SCHOOL_R) {
        if (secondPart) {
            system->event.script = Ov000_LoadScriptByName(gGoToSchoolR1ScriptName);
        } else {
            system->event.script = Ov000_LoadScriptByName(gStoryGoSchoolR0ScriptName);
        }
        system->scriptStep = STORY_TRAVEL_NEXT;
    } else if (flags & STORY_GO_TEST) {
        if (secondPart) {
            system->event.script = Ov000_LoadScriptByName(gGoToTestPart2ScriptName);
        } else {
            system->event.script = Ov000_LoadScriptByName(gGoToTest0ScriptName);
        }
        system->scriptStep = STORY_TEST_NEXT;
    } else if (flags & STORY_GO_TEST_R) {
        if (secondPart) {
            system->event.script = Ov000_LoadScriptByName(gGoToTestRPart2ScriptName);
            system->scriptStep = STORY_TEST_NEXT;
        } else {
            system->event.script = Ov000_LoadScriptByName(gStoryGoToTestRFirstScriptName);
            system->scriptStep = STORY_TRAVEL_NEXT;
        }
    }

    return 1;
}

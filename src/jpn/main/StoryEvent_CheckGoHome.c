#include "../game/system_calls.h"

extern u32 StoryEvent_GetTrigger(StoryRequest *event);

int StoryEvent_CheckGoHome(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int trigger;

    if (event->chapterScript == 0 && system->scriptStep == 0 &&
        SysWork_GetTime() == 0xff &&
        ((unsigned int)((unsigned int)*(int *)((char *)system + 0x900) << 7) >> 0x1f) == 0) {
        trigger = StoryEvent_GetTrigger(event);
        if (trigger == 2 || trigger == 5 || trigger == 7) {
            event->flags |= STORY_GO_HOME;
            return 1;
        }
    }
    return 0;
}

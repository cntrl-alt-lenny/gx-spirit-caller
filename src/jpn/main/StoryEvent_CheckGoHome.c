#include "../game/system_calls.h"

extern u32 StoryEvent_GetTrigger(StoryRequest *event);

#define DAY_OVER 0xff

/* Asks for the script that sends the player home when the day is over. Returns 1 if it did. */
int StoryEvent_CheckGoHome(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();
    int trigger;

    if (event->chapterScript == 0 && system->scriptStep == STORY_READY &&
        SysWork_GetTime() == DAY_OVER && system->staysUp == 0) {
        trigger = StoryEvent_GetTrigger(event);
        if (trigger == 2 || trigger == 5 || trigger == 7) {
            event->flags |= STORY_GO_HOME;
            return 1;
        }
    }
    return 0;
}

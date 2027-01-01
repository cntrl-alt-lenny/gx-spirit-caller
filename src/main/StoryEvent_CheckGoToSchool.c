#include "game/story_events.h"
#include "game/system_calls.h"

/* At the start of a weekday, asks for the script that sends the player to school, on Monday to the
 * test. The _R scripts start in the player's room. Always returns 0. */
int StoryEvent_CheckGoToSchool(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (event->chapterScript == 0 && system->scriptStep == STORY_READY &&
        SysWork_GetTimeSlot() == 0 && SysWork_IsWeekday() &&
        (StoryEvent_GetTrigger(event) == STORY_TRIGGER_MAP ||
        StoryEvent_GetTrigger(event) == STORY_TRIGGER_ROOM)) {
        if (SysWork_GetWeekday() == MONDAY) {
            if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_ROOM) {
                event->flags |= STORY_GO_TEST_R;
            } else {
                event->flags |= STORY_GO_TEST;
            }
        } else {
            if (StoryEvent_GetTrigger(event) == STORY_TRIGGER_ROOM) {
                event->flags |= STORY_GO_SCHOOL_R;
            } else {
                event->flags |= STORY_GO_SCHOOL;
            }
        }
    }
    return 0;
}

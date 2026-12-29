#include "../game/story_events.h"
#include "../game/system_calls.h"

int StoryEvent_CheckGoToSchool(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (event->chapterScript == 0 && system->scriptStep == 0 && SysWork_GetTimeSlot() == 0 &&
        SysWork_IsWeekday() &&
        (StoryEvent_GetTrigger(event) == 5 || StoryEvent_GetTrigger(event) == 4)) {
        if (SysWork_GetWeekday() == 1) {
            if (StoryEvent_GetTrigger(event) == 4) {
                event->flags |= STORY_GO_TEST_R;
            } else {
                event->flags |= STORY_GO_TEST;
            }
        } else {
            if (StoryEvent_GetTrigger(event) == 4) {
                event->flags |= STORY_GO_SCHOOL_R;
            } else {
                event->flags |= STORY_GO_SCHOOL;
            }
        }
    }
    return 0;
}

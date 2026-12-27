#include "../game/system_calls.h"

extern u32 StoryEvent_GetTrigger(StoryRequest *event);

int StoryEvent_CheckGoToSchool(StoryRequest *event) {
    SavedSystem *system = SAVED_SYSTEM();

    if (!(event->chapterScript == 0 && system->scriptStep == 0)) {
        goto done;
    }
    if (SysWork_GetTimeSlot() != 0) {
        goto done;
    }
    if (SysWork_IsWeekday() == 0) {
        goto done;
    }

    if (StoryEvent_GetTrigger(event) != 5) {
        if (StoryEvent_GetTrigger(event) != 4) {
            goto done;
        }
    }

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

done:
    return 0;
}

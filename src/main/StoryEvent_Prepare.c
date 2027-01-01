#include "game/story_chapters.h"
#include "game/story_events.h"
#include "game/system_calls.h"
#include "game/system_work.h"

void StoryEvent_Prepare(StoryRequest *event) {
    int found, goHome, goToSchool;      /* the answers of the three checks */

    GetSystemWork();
    SysWork_GetDuelistThunk();
    (void)StoryEvent_GetTrigger(event);
    event->flags = 0;
    event->chapterScript = 0;
    event->script = 0;
    event->value = -1;
    event->kind = -1;
    Story_DispatchChapter(event);
    if (event->chapterScript != 0) {
        return;
    }
    found = StoryEvent_CheckDuelist(event);
    goHome = StoryEvent_CheckGoHome(event);
    found |= goHome;
    goToSchool = StoryEvent_CheckGoToSchool(event);
    if ((found | goToSchool) == 0) {
        event->flags18 |= STORY_UNK_1000000;
    }
}

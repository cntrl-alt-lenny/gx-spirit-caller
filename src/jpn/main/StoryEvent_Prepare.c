#include "../game/system_work.h"

extern int SysWork_GetDuelistThunk(void);
extern u32 StoryEvent_GetTrigger(StoryRequest *event);
extern void Story_DispatchChapter(StoryRequest *event);
extern int StoryEvent_CheckDuelist(StoryRequest *event);
extern int StoryEvent_CheckGoHome(StoryRequest *event);
extern int StoryEvent_CheckGoToSchool(StoryRequest *event);

void StoryEvent_Prepare(StoryRequest *event) {
    int duelist, home, school;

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
    duelist = StoryEvent_CheckDuelist(event);
    home = StoryEvent_CheckGoHome(event);
    duelist |= home;
    school = StoryEvent_CheckGoToSchool(event);
    if ((duelist | school) == 0) {
        event->flags18 |= 0x1000000;
    }
}

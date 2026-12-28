#include "../game/scene2d.h"

/* Set a flag for duelist 4 at place 106 during the first chapters. */
extern void Story_SetEarlyLighthouseDuelist4Flag(void);
/* Read the current duelist. This caller omits the unused argument. */
extern int SysWork_GetDuelistThunk(void);
extern void SysWork_SetNextScene(int scene);
extern int Duelist_IsSpirit(int id);
extern unsigned int SysWork_GetDuelResult(void);
extern int SysWork_GetPlace(void);
extern void SysWork_SetDuelist(int duelist);
extern int Duelist_IsValid(int duelist);
/* Check whether to switch to scene 7 after winning. */
extern int Story_IsShadowDuel(void);
extern int Story_LoadGoHomeScript(void);
extern int Story_LoadGoToScript(int flags, int secondPart);
extern void StoryEvent_Prepare(StoryRequest *event);
/* Prepare the meeting or duel with the current duelist. */
extern void StoryEvent_HandleMeeting(void);
extern void Story_StartChapterScript(void);
extern void StoryEvent_HandleDuelEnd(StoryRequest *event);
/* The original caller passes a duelist ID although the current C callee ignores it. */
extern void PlayerTitle_CheckSpirits(int id);
extern void PlayerTitle_CheckRecipes(void);
extern void PlayerTitle_CheckDuelists(int id);
extern void Mail_CheckThirtyDuels(int duelist);
extern void Ov000_RunScriptFile(char *path);
extern char gNoPersonScriptPath[];

StoryRequest *Story_PrepareScript(void) {
    SavedSystem *system = SAVED_SYSTEM();
    int duelResult;
    int duelist;

    system->showWindow = 0;
    system->hideWindow = 0;
    switch (system->scriptStep) {
    case STORY_TEST_NEXT:
        if (system->event.flags & STORY_GO_TEST) {
            Story_LoadGoToScript(STORY_GO_TEST, 1);
        }
        system->event.nextScene = 0;
        system->scriptStep = STORY_READY;
        system->event.flags = 0;
        break;
    case STORY_TRAVEL_NEXT:
        if (system->event.flags & STORY_GO_SCHOOL_R) {
            Story_LoadGoToScript(STORY_GO_SCHOOL_R, 1);
            system->scriptStep = STORY_READY;
            system->event.flags = 0;
        } else if (system->event.flags & STORY_GO_TEST_R) {
            Story_LoadGoToScript(STORY_GO_TEST_R, 1);
            system->scriptStep = STORY_TEST_NEXT;
            system->event.flags = STORY_GO_TEST;
        }
        system->event.nextScene = 0;
        break;
    case STORY_CHECK_DUEL:
        if (gSave.spiritDuelPending == 1) {
            system->scriptStep = STORY_AFTER_DUEL;
            system->event.nextScene = 1;
        } else {
            system->event.nextScene = 0;
            system->scriptStep = STORY_READY;
            SysWork_SetDuelist(0);
        }
        system->event.script = 0;
        break;
    case STORY_AFTER_DUEL:
        duelResult = SysWork_GetDuelResult();
        PlayerTitle_CheckSpirits(system->event.duelist);
        PlayerTitle_CheckDuelists(system->event.duelist);
        PlayerTitle_CheckRecipes();
        Mail_CheckThirtyDuels(system->event.duelist);
        StoryEvent_HandleDuelEnd(&system->event);
        system->event.nextScene = 0;
        system->scriptStep = STORY_READY;
        system->event.flags = 0;
        if (Duelist_IsSpirit(system->event.duelist)) {
            system->hideWindow = 1;
        } else {
            system->showWindow = 1;
        }
        SysWork_SetDuelist(0);
        if (duelResult == 1 && Story_IsShadowDuel()) {
            SysWork_SetNextScene(7);
        }
        break;
    default:
        Story_SetEarlyLighthouseDuelist4Flag();
        if (system->event.flags == 0 && system->event.chapterScript == 0) {
            StoryEvent_Prepare(&system->event);
        }
        system->event.flags18 &= ~0x2000000;
        if (system->event.chapterScript != 0) {
            Story_StartChapterScript();
            system->event.flags = 0;
            system->event.chapterScript = 0;
            system->event.flags18 |= 0x2000000;
            SysWork_SetDuelist(0);
        } else {
            duelist = SysWork_GetDuelistThunk();
            if (Duelist_IsValid(duelist) && SysWork_GetPlace() != 101) {
                StoryEvent_HandleMeeting();
            } else if (system->event.flags & STORY_GO_HOME) {
                Story_LoadGoHomeScript();
                system->event.flags = 0;
            } else if (system->event.flags & STORY_GO_SCHOOL) {
                Story_LoadGoToScript(STORY_GO_SCHOOL, 0);
                system->event.flags = 0;
            } else if (system->event.flags & STORY_GO_SCHOOL_R) {
                Story_LoadGoToScript(STORY_GO_SCHOOL_R, 0);
            } else if (system->event.flags & STORY_GO_TEST) {
                Story_LoadGoToScript(STORY_GO_TEST, 0);
            } else if (system->event.flags & STORY_GO_TEST_R) {
                Story_LoadGoToScript(STORY_GO_TEST_R, 0);
            } else {
                system->event.flags = 0;
                system->event.chapterScript = 0;
                Ov000_RunScriptFile(gNoPersonScriptPath);
            }
            if (Duelist_IsSpirit(duelist)) {
                system->hideWindow = 1;
            } else {
                system->showWindow = 1;
            }
            SysWork_SetDuelist(0);
        }
        system->event.trigger = 0;
        system->event.flags18 &= ~0x1000000;
        break;
    }
    return &system->event;
}

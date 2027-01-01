#include "game/story_paths.h"
#include "game/duelist.h"
#include "game/mail_tables.h"
#include "game/player_rewards.h"
#include "game/scene.h"
#include "game/story_events.h"
#include "game/system_calls.h"
#include "game/scene2d.h"

extern void Ov000_RunScriptFile(char *path);

/* Chooses what the story shows next: the second half of a way to school or test, the script
 * after a duel, a chapter script, a meeting, a way home, to school or to a test, or the script
 * for an empty place. Returns the request. */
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
        if (duelResult == RESULT_LOST && Story_IsShadowDuel()) {
            SysWork_SetNextScene(NEXT_SCENE_GAME_OVER);
        }
        break;
    default:
        Story_SetEarlyLighthouseDuelist4Flag();
        if (system->event.flags == 0 && system->event.chapterScript == 0) {
            StoryEvent_Prepare(&system->event);
        }
        system->event.flags18 &= ~STORY_CHAPTER_SCRIPT_STARTED;
        if (system->event.chapterScript != 0) {
            Story_StartChapterScript();
            system->event.flags = 0;
            system->event.chapterScript = 0;
            system->event.flags18 |= STORY_CHAPTER_SCRIPT_STARTED;
            SysWork_SetDuelist(0);
        } else {
            duelist = SysWork_GetDuelistThunk();
            if (Duelist_IsValid(duelist) && SysWork_GetPlace() != MAP_EVENT_PLACE) {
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
        system->event.flags18 &= ~STORY_UNK_1000000;
        break;
    }
    return &system->event;
}

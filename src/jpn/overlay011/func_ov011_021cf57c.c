/* The script that runs when the player has arrived, or when the story goes on: the window closes,
 * the script runs, the window comes back. */
#include "../game/ov011_core.h"

extern void Ov011_MeetPerson(void);

/* Whether the script starts with the window open. */
static inline int isWindowWanted(void) {
    MapWork *map = &gOv011_Map;

    if (gOv011_MapScene.work.script.chapterScript) {
        return 0;
    }
    if (SYSTEM_WORK()->hideWindow) {
        return 0;
    }
    if (SYSTEM_WORK()->showWindow) {
        return 1;
    }
    if (map->enterPlace) {
        return 0;
    }
    if (map->script.flags & SCRIPT_FLAGS_NO_WINDOW) {
        return 0;
    }
    return 1;
}

/* One frame of the script, if there is one. */
void Ov011_UpdateScript(void) {
    MapWork *map = &gOv011_Map;

    switch (gOv011_MapScene.work.scriptStep) {
    case SCRIPT_STEP_NONE:
        break;
    case SCRIPT_STEP_START:
        if (Ov000_GetWindowStyle() && Ov000_IsWindowOpen()) {
            Ov011_HideWindow();
        }
        map->scriptStep++;
        break;
    case SCRIPT_STEP_RUN:
        if (Ov000_IsWindowMoving() == 0) {
            map->script.chapterScript = 0;
            map->script.flags = 0;
            if (map->scriptKind == SCRIPT_STORY) {
                StoryEvent_PreviewScript(&map->script);
                Story_PrepareScript();
                Ov000_StartScript(SCRIPT_WORK()->script);
                map->storyFollows = 0;
                Ov011_UpdateAmbience(VIEW_ISLAND);
            } else {
                Ov011_MeetPerson();
            }
            Ov000_PauseScript(1);
            Ov000_HideTimeBar(1);
            Ov000_SetWindowStyle(0);
            if (isWindowWanted() && Ov000_IsWindowOpen() == 0) {
                SYSTEM_WORK()->showWindow = 0;
                Ov011_ShowWindow();
            }
            SYSTEM_WORK()->hideWindow = 0;
            Ov000_LoadWindowFrame(0);
            Ov000_SetNameColour(9);
            Ov011_EndHighlight();
            map->scriptStep++;
        }
        Ov011_UpdateChoice();
        break;
    case SCRIPT_STEP_HIDE:
        if (Ov000_IsWindowMoving() == 0 && Ov011_GetHighlightPhase() == HIGHLIGHT_OFF) {
            if (map->view == VIEW_AREA) {
                REG_BG2CNT = (REG_BG2CNT & ~BGCNT_PRIORITY) | 1;
                REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 1;
            }
            Ov000_ShowFinger(0);
            Ov000_PauseScript(0);
            map->scriptStep++;
        }
        Ov011_UpdateChoice();
        break;
    case SCRIPT_STEP_WAIT:
        if (Ov000_IsScriptDone() == 0) {
            return;
        }
        REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 2;
        Ov000_ShowFinger(1);
        if (SysWork_GetNextScene() == 0) {
            u32 second, first;

            StoryEvent_SetTrigger(STORY_TRIGGER_MAP);
            second = StoryEvent_HasPendingEvent();
            first = Story_GetEventState();
            map->storyFollows = first | second;
            if (map->storyFollows == 0) {
                Ov011_PlacePeople();
            }
            if (map->view && map->storyFollows == 0 && map->enterPlace == 0) {
                Ov011_HideWindow();
            }
            map->enterPlace = 0;
            map->confirmed = 0;
        }
        map->scriptStep++;
        break;
    case SCRIPT_STEP_SHOW:
        if (Ov000_IsWindowMoving()) {
            return;
        }
        if (Ov000_IsWindowOpen() == 0) {
            if (map->view == VIEW_ISLAND) {
                Ov000_SetWindowStyle(0);
            } else {
                Ov000_SetWindowStyle(1);
            }
            Ov000_HideTimeBar(0);
            Ov000_LoadWindowFrame(0);
            Ov011_ShowWindow();
        }
        map->scriptStep++;
        break;
    case SCRIPT_STEP_END:
        if (Ov000_IsWindowMoving()) {
            return;
        }
        Ov011_StartHighlight();
        if (SysWork_GetNextScene() == 0 && map->storyFollows == 0) {
            Ov011_ShowChoiceText();
        }
        map->scriptStep = SCRIPT_STEP_NONE;
        break;
    }
}

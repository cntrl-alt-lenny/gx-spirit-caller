/* The script that runs when the player has arrived, or when the story goes on: the window closes,
 * the script runs, the window comes back. */
#include "game/ov011_core.h"

/* Request a script for the map update to start. */
void Ov011_RequestMapScript(void) {
    gOv011_MapScene.work.scriptStep = SCRIPT_STEP_START;
}

int Ov011_IsMapScriptIdle(void) {
    return gOv011_MapScene.work.scriptStep == SCRIPT_STEP_NONE;
}

/* Who the next duel is against, its kind, and where. */
void Ov011_SetDuel(int opponent, int kind, int field) {
    SysWork_GetStoryEvent()->duelist = opponent;
    SysWork_GetStoryEvent()->duelKind = kind;
    SysWork_GetStoryEvent()->duelPlace = field;
}

/* Start the chosen story script and return the duel field for the current spot. */
int Ov011_StartStoryAndGetSpotField(void) {
    u32 time;

    StoryEvent_PreviewScript(&gOv011_Map.script);
    Story_PrepareScript();
    Ov000_StartScript(SysWork_GetStoryEvent()->script);
    time = SysWork_GetTime();
    return Ov011_GetSpotField(gOv011_MapScene.work.area, gOv011_MapScene.work.spot, time);
}

/* The Duel Academy and the Red Dorm have scenes of their own. */
int Ov011_IsPlaceWithScene(int slot) {
    if (Ov011_GetSlotKind(slot) == SLOT_PLACE) {
        switch (Ov011_GetSlotPlace(slot)) {
        case PLACE_DUEL_ACADEMY:
        case PLACE_RED_DORM:
            return 1;
        }
    }
    return 0;
}

/* The player has arrived at what the radar had found. In a place: runs the script of the duelist
 * who is there or of the story, starts the scene of the place, or says that nobody is here.
 * Outside: the script of the duelist or the event. */
void Ov011_MeetPerson(void) {
    MapWork *map = &gOv011_Map;
    int place, duelist, number;

    StoryEvent_SetTrigger(STORY_TRIGGER_MEETING);
    Ov011_UpdateAmbience(VIEW_ISLAND);
    gOv011_MapScene.work.enterPlace = 0;
    if (Ov011_GetSlotKind(gOv011_MapScene.work.targetSlot) == SLOT_PLACE) {
        place = Ov011_GetSlotPlace(map->targetSlot);
        number = place + PLACE_NUMBER;
        duelist = Ov011_FindDuelistToTalkToInPlace(place);
        SysWork_SetPlace(number);
        SysWork_GetStoryEvent()->place = number;
        number = Ov011_GetPlaceField(number, SysWork_GetTime());
        if (duelist) {
            SysWork_SetDuelist(duelist);
            Ov011_SetDuelistTalkedHere(duelist, 1);
            Ov011_StartStoryAndGetSpotField();
        } else {
            SysWork_SetDuelist(0);
            StoryEvent_SetTrigger(STORY_TRIGGER_MAP);
            if (Story_GetEventState() || StoryEvent_HasPendingEvent()) {
                Ov011_StartStoryAndGetSpotField();
            } else if (Ov011_IsPlaceWithScene(map->targetSlot)) {
                Ov011_LeaveMap();
                map->scriptStep = SCRIPT_STEP_HIDE;
                map->enterPlace = 1;
            } else {
                Ov000_RunScriptFile(gOv011_PathNoPerson);
                GetSystemWork()->showWindow = 1;
            }
        }
    } else {
        duelist = Ov011_GetPersonDuelist(map->targetSlot);
        if (duelist == DUELIST_EVENT && SysWork_IsVisitEventSeen() == 0) {
            SysWork_SetPlace(NUMBER_EVENT);
            SysWork_SetDuelist(Ov011_GetPersonEvent(map->targetSlot));
            SysWork_SetVisitEventSeen(1);
        } else if (duelist != DUELIST_EVENT) {
            if (Duelist_GetState(duelist)->talkedHere == 0) {
                if (map->spot == 0) {
                    u32 colour = Ov011_GetHitMapColour(map->playerX >> 12, map->playerY >> 12);
                    u32 *bits = (u32 *)&map->view + 1;      /* the word that has map->spot */

                    /* This is map->spot = colour. The plain assignment gives other registers. */
                    *bits = ((colour << 28) >> 15) | (*bits & ~0x1e000);
                }
                SysWork_SetDuelist(duelist);
                Ov011_SetDuelistTalkedHere(duelist, 1);
            } else {
                StoryEvent_SetTrigger(STORY_TRIGGER_MAP);
            }
        } else {
            StoryEvent_SetTrigger(STORY_TRIGGER_MAP);
        }
        number = Ov011_StartStoryAndGetSpotField();
    }
    /* number is the field now. */
    if ((SysWork_GetStoryEvent()->flags & SCRIPT_FLAG_100)
            || (SysWork_GetStoryEvent()->flags & STORY_SHADOW_DUEL)) {
        Ov011_SetDuel(duelist, 0, number);
    } else {
        SysWork_GetStoryEvent()->place = 0;
    }
}

/* Whether the script starts with the window open. */
static inline int isWindowWanted(void) {
    MapWork *map = &gOv011_Map;

    if (gOv011_MapScene.work.script.chapterScript) {
        return 0;
    }
    if (GetSystemWork()->hideWindow) {
        return 0;
    }
    if (GetSystemWork()->showWindow) {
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
                Ov000_StartScript(SysWork_GetStoryEvent()->script);
                map->storyFollows = 0;
                Ov011_UpdateAmbience(VIEW_ISLAND);
            } else {
                Ov011_MeetPerson();
            }
            Ov000_PauseScript(1);
            Ov000_HideTimeBar(1);
            Ov000_SetWindowStyle(WINDOW_NAMED);
            if (isWindowWanted() && Ov000_IsWindowOpen() == 0) {
                GetSystemWork()->showWindow = 0;
                Ov011_ShowWindow();
            }
            GetSystemWork()->hideWindow = 0;
            Ov000_LoadWindowFrame(0);
            Ov000_SetNameColour(NAME_COLOUR);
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
                Ov000_SetWindowStyle(WINDOW_NAMED);
            } else {
                Ov000_SetWindowStyle(WINDOW_CENTRED);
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

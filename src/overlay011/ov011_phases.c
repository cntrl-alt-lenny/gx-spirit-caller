/* The two phases of the map: PHASE_ARRIVAL looks whether the story goes on and runs its scripts,
 * PHASE_CHOOSING lets the player choose and walk. Both change the view between the island and an
 * area. */
#include "game/ov011_core.h"

/* How white the lower screen is, 0 to 16, as a sine; an angle of 0x4000 is a right one. */
#define BRIGHTNESS_AT(angle) (SINE(angle) * 16 >> 12)

/* Back to the choice, after a menu that was closed. */
void Ov011_ResumeMapAfterMenu(void) {
    MapWork *map = &gOv011_Map;

    gOv011_MapScene.work.step = STEP_READY;
    Ov011_ResetButtons();
    Ov011_UpdatePlaces();
    gOv011_MapScene.work.updateChoice = 1;
    gOv011_MapScene.work.busy = 0;
    gOv011_MapScene.work.menuButton = 0;
    Ov011_ScrollToTarget();
    gOv011_MapScene.work.freeScroll = 0;
    Ov011_StartHighlight();
    switch (gOv011_MapScene.work.view) {
    case VIEW_ISLAND:
        REG_BG0CNT = (REG_BG0CNT & ~BGCNT_PRIORITY) | 2;
        break;
    case VIEW_AREA:
        break;
    }
    map->confirmed = 0;
}

void Ov011_SetPhase(int phase) {
    gOv011_MapScene.work.phase = phase;
    gOv011_MapScene.work.step = STEP_READY;
}

/* Fades the map out after a moment. */
void Ov011_LeaveMap(void) {
    gOv011_MapScene.work.leaveDelay = 8;
    Ov011_SetPhase(PHASE_CHOOSING);
    gOv011_MapScene.work.step = STEP_LEAVE_MAP;
}

/* Goes on with the phase after a change of the view. */
void Ov011_FinishViewChange(void) {
    u32 phase = gOv011_MapScene.work.phase;
    MapWork *map = &gOv011_Map;

    switch (phase) {
    case PHASE_ARRIVAL:
        map->step = STEP_SCRIPT;
        break;
    case PHASE_CHOOSING:
        map->step = STEP_READY;
        break;
    }
}

/* One frame of STEP_WALK_TO_AREA to STEP_ZOOM_OUT. The picture of the island grows around the area
 * while the screen turns white, and then the area appears out of the white; back it is the other
 * way round. */
void Ov011_UpdateViewChange(void) {
    MapWork *map = &gOv011_Map;
    int timer, brightness;

    switch (gOv011_MapScene.work.step) {
    case STEP_WALK_TO_AREA:
        if (!Ov011_HasArrived()) {
            return;
        }
        Ov011_EndWalking();
        Ov011_SpendPathTime();
        Ov011_ClearPath();
        map->step++;
        break;
    case STEP_ZOOM_IN:
        timer = map->viewTimer;
        Ov000_RemoveBrightPlanes(SCREEN_MAIN, PLANES_AND_BACKDROP);
        Ov000_AddBrightPlanes(SCREEN_MAIN, PLANES_AND_BACKDROP);
        if (timer == 0) {
            Ov011_HideWindow();
        }
        if (timer >= 256) {
            brightness = timer - 256;
            if (brightness > 256) {
                brightness = 256;
            }
            Ov000_SetBrightness(SCREEN_MAIN, BRIGHTNESS_AT((brightness << 14) / 256));
        }
        map->viewTimer = timer + 20;
        if (map->viewTimer > 512) {
            map->viewTimer = 0;
            map->step++;
            Ov000_SetBrightness(SCREEN_MAIN, 16);
            Ov000_UpdateScreens();
            Ov011_OpenView(VIEW_AREA);
            Ov000_SetWindowStyle(WINDOW_CENTRED);
            Ov000_LoadWindowFrame(0);
        }
        break;
    case STEP_SHOW_AREA:
        timer = map->viewTimer + 8;
        if (timer > 255) {
            timer = 255;
        }
        map->viewTimer = timer;
        Ov000_HidePlanes(SCREEN_MAIN, PLANE_BG3);
        Ov000_SetBrightness(SCREEN_MAIN, BRIGHTNESS_AT((timer << 14) / 255 + 0x4000));
        if (timer == 255) {
            Ov011_ShowWindow();
            Ov011_FinishViewChange();
            map->viewTimer = 0;
            Ov011_StartHighlight();
        }
        Ov011_UpdatePlaces();
        break;
    case STEP_LEAVE_AREA:
        timer = map->viewTimer;
        if (timer == 0) {
            Ov011_HideWindow();
        }
        timer += 16;
        if (timer > 255) {
            timer = 255;
        }
        map->viewTimer = timer;
        Ov000_HidePlanes(SCREEN_MAIN, PLANE_BG0);
        Ov000_SetBrightness(SCREEN_MAIN, BRIGHTNESS_AT((timer << 14) / 255));
        if (timer == 255 && !Ov000_IsWindowMoving()) {
            map->step++;
            map->viewTimer = 512;
            Ov000_SetBrightness(SCREEN_MAIN, 16);
            Ov000_UpdateScreens();
            Ov011_OpenView(VIEW_ISLAND);
            Ov000_SetWindowStyle(WINDOW_NAMED);
            Ov000_LoadWindowFrame(0);
            Ov011_ShowWindow();
        }
        Ov011_UpdatePlaces();
        break;
    case STEP_ZOOM_OUT:
        timer = map->viewTimer - 20;
        if (timer < 0) {
            timer = 0;
        }
        map->viewTimer = timer;
        Ov000_RemoveBrightPlanes(SCREEN_MAIN, PLANES_AND_BACKDROP);
        Ov000_AddBrightPlanes(SCREEN_MAIN, PLANES_AND_BACKDROP);
        if (timer >= 256) {
            brightness = timer - 256;
            if (brightness > 256) {
                brightness = 256;
            }
            Ov000_SetBrightness(SCREEN_MAIN, BRIGHTNESS_AT((brightness << 14) / 256));
        }
        if (timer < 256) {
            map->viewTimer = 0;
            Ov000_SetBrightness(SCREEN_MAIN, 0);
            if (Ov011_IsMapScriptIdle()) {
                Ov000_DrawText(GameText_Get(TEXT_TOUCH_AN_AREA), 0);
            }
            map->updateChoice = 1;
            Ov011_UpdateChoice();
            map->helpShown = 1;
            Ov011_FinishViewChange();
            Ov011_StopHighlight();
        }
        break;
    }
}

/* Where the goal duelist is: the duelist's own number, or the number of the place. */
int Ov011_GetGoal(void) {
    u32 goal = gOv011_MapScene.work.goalDuelist;

    if (Duelist_GetState(goal)->area >= DUELIST_INSIDE) {
        goal = Duelist_GetState(goal)->area + PLACE_NUMBER - DUELIST_INSIDE;
    }
    return goal;
}

/* Runs a script before the player can choose. */
void Ov011_StartStory(int kind) {
    gOv011_MapScene.work.scriptKind = kind;
    Ov011_RequestMapScript();
    Ov011_StopHighlight();
    gOv011_MapScene.work.step = STEP_SCRIPT;
}

/* One frame of PHASE_ARRIVAL; returns 1 when the scene ends. */
int Ov011_UpdateArrival(void) {
    MapWork *map = &gOv011_Map;
    int over = 0;

    switch (gOv011_MapScene.work.step) {
    case STEP_READY:
        StoryEvent_ClearNextSceneAndPlace();
        if (map->goalDuelist) {
            map->step = STEP_GO_TO_GOAL;
        } else if (map->scriptKind == SCRIPT_MEETING) {
            Ov011_RequestMapScript();
            map->step = STEP_SCRIPT;
        } else {
            StoryEvent_SetTrigger(STORY_TRIGGER_MAP);
            if (map->view == VIEW_AREA && (Story_GetEventState() || StoryEvent_HasPendingEvent())) {
                Ov011_StartStory(SCRIPT_STORY);
            } else {
                Ov011_SetPhase(PHASE_CHOOSING);
            }
        }
        Ov011_UpdateChoice();
        Ov011_UpdatePlaces();
        break;
    case STEP_SCRIPT:
        if (map->goalStarted && !map->goalDuelist) {
            Ov011_RequestMapScript();
            map->goalStarted = 0;
        } else if (Ov011_IsMapScriptIdle() && !map->goalDuelist) {
            if (SysWork_GetNextScene()) {
                if (!GetSystemWork()->noFade) {
                    Ov000_FadeOut(0, 16);
                }
                map->step++;
            } else {
                StoryEvent_SetTrigger(STORY_TRIGGER_MAP);
                if (Story_GetEventState() || StoryEvent_HasPendingEvent()) {
                    map->step = STEP_READY;
                } else {
                    if (map->scriptKind == SCRIPT_MEETING) {
                        Ov011_StartHighlight();
                        Ov011_ResetButtons();
                        map->menuButton = 0;
                        Ov011_ScrollToTarget();
                        map->freeScroll = 0;
                    }
                    Ov011_SetPhase(PHASE_CHOOSING);
                    map->scriptKind = SCRIPT_NONE;
                }
            }
        }
        Ov011_UpdateChoice();
        Ov011_UpdatePlaces();
        break;
    case STEP_SCRIPT_FADE_OUT:
        if (Ov000_IsFadeOver()) {
            over = 1;
        }
        Ov011_UpdateChoice();
        Ov011_UpdatePlaces();
        break;
    case STEP_GO_TO_GOAL:
        if (Ov000_IsFadeOver()) {
            if (!map->goalStarted) {
                Ov011_GoToGoal(Ov011_GetGoal());
            }
            map->goalStarted = 1;
            if (!map->goalDuelist && !Ov011_GetGoalStep()) {
                map->step = STEP_SCRIPT;
            }
        }
        Ov011_UpdateChoice();
        Ov011_UpdatePlaces();
        break;
    default:
        Ov011_UpdateViewChange();
        break;
    }
    return over;
}

/* Opens a menu with two choices. */
static inline void openMenu(int heading, int choices) {
    char *headingText = Ov000_FillInNames(GameText_Get(heading));
    char *choicesText = Ov000_FillInNames(GameText_Get(choices));

    Ov000_OpenMenu(0, headingText, choicesText, 1);
    Ov000_HidePlanes(SCREEN_MAIN, PLANE_BG0);
}

/* One frame of PHASE_CHOOSING; returns 1 when the scene ends. */
int Ov011_UpdateChoosing(void) {
    MapWork *map = &gOv011_Map;
    int over = 0;
    int heading, choices, ready, part;

    switch (gOv011_MapScene.work.step) {
    case STEP_READY:
        Ov011_UpdateChoice();
        Ov011_UpdatePlaces();
        break;
    case STEP_CONFIRMED:
        Ov011_StopHighlight();
        switch (map->view) {
        case VIEW_AREA:
            REG_BG2CNT &= ~BGCNT_PRIORITY;
            REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 1;
            Ov011_EndHighlight();
            break;
        case VIEW_ISLAND:
            REG_BG2CNT &= ~BGCNT_PRIORITY;
            REG_BG0CNT = (REG_BG0CNT & ~BGCNT_PRIORITY) | 1;
            break;
        }
        map->step++;
        /* fall through */
    case STEP_WALK:
        heading = TEXT_WHAT_WILL_YOU_DO;
        choices = heading + 1;                  /* TEXT_ENTER_OR_NOT */
        ready = Ov011_HasPath() == 0;
        if (Ov000_IsButtonChosen(&map->buttons[BUTTON_PDA])) {
            heading = TEXT_PDA_MENU;
            ready = 1;
            choices = heading + TEXT_MENU_CHOICES;
        } else if (Ov000_IsButtonChosen(&map->buttons[BUTTON_DISK])) {
            heading = TEXT_DUELIST_MENU;
            ready = 1;
            choices = heading + TEXT_MENU_CHOICES;
        }
        Ov011_FadeHighlight();
        Ov011_UpdatePlaces();
        if (Ov011_GetHighlightPhase() != HIGHLIGHT_OFF) {
            break;
        }
        if (ready == 0 && Ov011_HasArrived() == 0) {
            break;
        }
        if (Ov000_IsBackgroundChanging() != 0) {
            break;
        }
        if (map->view == VIEW_AREA) {
            if (Ov011_HasPath() == 0) {
                part = 0;
            } else {
                part = Ov011_GetPathTime();
            }
            part = Time_GetPartOfDay(part + SysWork_GetTime());
            if (part != map->partOfDay) {
                map->partOfDay = part;
                Ov011_ShowPictureAt(part, 0);
            }
        }
        if (ready) {
            openMenu(heading, choices);
            map->step++;
        } else {
            if (Ov011_GetSlotKind(map->targetSlot) == SLOT_PLACE) {
                if (Ov011_FindDuelistToTalkToInPlace(Ov011_GetSlotPlace(map->targetSlot))) {
                    map->step = STEP_ENTER;
                } else {
                    openMenu(heading, choices);
                    map->step++;
                }
                Ov011_SpendPathTime();
                Ov011_ClearPath();
                Ov011_EndWalking();
            } else {
                map->step = STEP_ENTER;
                Ov011_SpendPathTime();
                Ov011_ClearPath();
                Ov011_EndWalking();
            }
        }
        Ov011_StartMusic();
        break;
    case STEP_MENU:
        Ov011_UpdatePlaces();
        if (Ov000_IsMenuDone()) {
            if (Ov000_GetMenuChoice() == 0) {
                Ov011_ResumeMapAfterMenu();
            } else if (Ov000_IsButtonChosen(&map->buttons[BUTTON_PDA])) {
                Ov011_LeaveMap();
            } else if (Ov000_IsButtonChosen(&map->buttons[BUTTON_DISK])) {
                Ov011_LeaveMap();
            } else {
                switch (Ov000_GetMenuChoice()) {
                case 1:                         /* "Enter" */
                    map->step = STEP_ENTER;
                    break;
                case 2:                         /* "Go to another location" */
                    Ov011_ResumeMapAfterMenu();
                    break;
                }
            }
        }
        break;
    case STEP_ENTER:
        Ov011_UpdatePlaces();
        if (Ov011_HasArrived()) {
            Ov011_SetPhase(PHASE_ARRIVAL);
            map->scriptKind = SCRIPT_MEETING;
        }
        break;
    case STEP_AFTER_SCRIPT:
        Ov011_UpdatePlaces();
        if (Ov011_IsMapScriptIdle()) {
            if (SysWork_GetNextScene()) {
                Ov011_LeaveMap();
                Ov011_StopHighlight();
            } else {
                Ov011_StartHighlight();
                map->step = STEP_READY;
                Ov011_ResetButtons();
                map->menuButton = 0;
                Ov011_ScrollToTarget();
                map->freeScroll = 0;
            }
        }
        break;
    case STEP_LEAVE_MAP:
        if (Ov011_GetSpot()) {
            Ov011_GetHighlightPhase();      /* the result is not used */
        }
        Ov011_UpdatePlaces();
        if (map->leaveDelay) {
            map->leaveDelay--;
        }
        if (map->leaveDelay == 0) {
            if (GetSystemWork()->noFade == 0) {
                Ov000_FadeOut(0, 16);
            }
            map->step++;
        }
        Ov011_UpdateChoice();
        break;
    case STEP_FADE_OUT:
        Ov011_UpdatePlaces();
        if (Ov000_IsFadeOver()) {
            over = 1;
        }
        break;
    default:
        Ov011_UpdateViewChange();
        break;
    }
    return over;
}

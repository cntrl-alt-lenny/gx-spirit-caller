#include "game/ov013_core.h"

/* Before STEP_FADE_OUT, which ends the scene. */
#define FADE_OUT() \
    if (GetSystemWork()->noFade == 0) { \
        Ov000_FadeOut(0, 16); \
    }
/* Back to the menu of places. */
#define LEAVE_PLACE() \
    Ov000_HideWindow(); \
    work->step++;                       /* no use: the next step is set below */ \
    Ov000_ShowFinger(1); \
    work->step = STEP_HIDE_WINDOW_2

/* Third step: the menu of places, the picture of a place, and the scripts there. Returns 1 when the
 * scene ends. */
int Ov013_UpdateAcademy(void) {
    AcademyWork *work = &gOv013_Work;
    int done = 0;
    char arrivalPath[33];
    char afterwardsPath[33];
    RoomMenus roomMenus;
    int a, b, c;                        /* each one has several uses; the code only matches so */
    int i;
    Ov000Button *task;
    char *path;

    gOv000_DefaultCamera.flags |= 0x40;
    Ov013_ScrollBackgrounds();
    gOv013_Scene.work.scrollX -= FX(1) / 2;

    switch (gOv013_Scene.work.step) {
    case STEP_CHOOSE_PLACE:
        if (gSharedState.result != 0) {
            /* Back from the shop, or from another scene that began in a place. */
            switch (gSharedState.result - 1) {
            case PLACE_STORE:
            case PLACE_REFERENCE_ROOM:
                work->cameBack = 1;
                break;
            }
            Ov013_GoToPlace(gSharedState.result - 1, 1);
            work->fade = 0;
            work->step = STEP_SHOW_PICTURE;
            gSharedState.result = 0;
            break;
        }
        if (Ov000_IsMenuDone() != 0) {
            a = Ov000_GetMenuChoice();
            if (a == 0) {
                FADE_OUT();
                work->step = STEP_FADE_OUT;
            } else {
                a = work->choices[a - 1];
                if (a == CHOICE_NEXT_PAGE) {
                    a = work->page + 1;
                    if ((u32)a >= (u32)Ov013_GetPageCount()) {
                        work->page = 0;
                    } else {
                        work->page = a;
                    }
                    Ov013_OpenPlaceMenu(work->page);
                } else {
                    Ov013_GoToPlace(a, 0);
                    Ov000_HideWindow();
                    work->step++;
                }
            }
        }
        break;
    case STEP_HIDE_WINDOW:
        if (Ov000_IsWindowMoving() == 0) {
            work->fade = 255;
            Ov000_ShowPlanes(SCREEN_SUB, PLANE_BG0);
            Ov000_AddBlendPlanes(SCREEN_SUB, PLANE_BG0, PLANE_BG1);
            Ov000_SetBlendWeights(SCREEN_SUB, 0, 16);
            work->step++;
        }
        break;
    case STEP_SHOW_PICTURE:
        a = work->fade - 16;
        if (a < 0) {
            a = 0;
        }
        b = 255 - a;
        Ov000_SetBlendWeights(SCREEN_SUB, b * 16 / 255, 16 - b * 16 / 255);
        work->fade = (u8)a;
        if (a == 0) {
            work->step++;
        }
        break;
    case STEP_ARRIVE:
        Ov000_RemoveBlendPlanes(SCREEN_SUB, PLANE_BG0, 0);
        StoryEvent_SetTrigger(STORY_TRIGGER_ACADEMY);
        SysWork_SetPlace(work->place + FIRST_ACADEMY_PLACE);
        Ov000_ShowFinger(1);
        if (Story_GetEventState() != 0 || StoryEvent_HasPendingEvent() != 0) {
            Ov000_SetScriptMenuBack(0);
            Story_PrepareScript();
            Ov000_StartScript(SysWork_GetStoryEvent()->script);
            Ov000_ShowFinger(0);
            work->storyShown = 1;
            work->step++;
            Ov000_ShowWindow();
        } else {
            path = 0;
            Ov000_SetScriptMenuBack(1);
            Ov000_SetNameColour(NAME_COLOUR);
            switch (work->place) {
            case PLACE_STORE:
                if (work->cameBack) {
                    work->scripts = 0;
                } else {
                    work->scripts = Store_ChooseScripts(0);
                }
                break;
            case PLACE_REFERENCE_ROOM:
                if (work->cameBack) {
                    work->scripts = 0;
                } else {
                    work->scripts = ReferenceRoom_ChooseScripts(0);
                }
                break;
            default:
                if (!work->storyShown) {
                    path = gOv013_PathNoEvent;
                }
                break;
            }
            Ov000_ShowFinger(0);
            if (path) {
                Ov000_RunScriptFile(path);
            }
            Ov000_RemoveBlendPlanes(SCREEN_SUB, PLANE_BG0, 0);
            work->script = 0;
            if (work->scripts != 0) {
                work->step = STEP_START_ARRIVAL;
                Ov000_ShowWindow();
            } else if (work->storyShown) {
                LEAVE_PLACE();
                work->storyShown = 0;
            } else if (Ov013_StartPlaceScript() == 0) {
                LEAVE_PLACE();
            } else {
                work->step = STEP_PLACE_MENU;
                Ov000_ShowWindow();
            }
        }
        break;
    case STEP_STORY:
        if (Ov000_IsScriptDone() != 0) {
            if (SysWork_GetNextScene() != 0) {
                FADE_OUT();
                work->step = STEP_FADE_OUT;
            } else {
                work->step = STEP_ARRIVE;
            }
        }
        break;
    case STEP_START_ARRIVAL:
        while (!(work->scripts & (1 << work->script))) {
            work->script++;
        }
        Academy_GetScriptPath(work->script, arrivalPath);
        work->scripts &= ~(1 << work->script);
        work->script++;
        Ov000_RunScriptFile(arrivalPath);
        work->step++;
        break;
    case STEP_ARRIVAL:
        if (Ov000_IsScriptDone() != 0) {
            if (work->scripts != 0) {
                work->step = STEP_START_ARRIVAL;
            } else if (Ov013_StartPlaceScript() == 0) {
                LEAVE_PLACE();
            } else {
                work->step = STEP_PLACE_MENU;
            }
        }
        break;
    case STEP_START_AFTERWARDS:
        a = 1 << work->script;
        if (work->scripts == 0) {
            LEAVE_PLACE();
            work->cameBack = 0;
        } else {
            while (!(work->scripts & (1 << work->script))) {
                work->script++;
                a <<= 1;
            }
            switch (a) {
            case SCRIPT_PRE_LIST:
                /* The same script again for each list. */
                a = 0;
                while (!(GetSystemWork()->preLists & (1 << a))) {
                    a++;
                }
                /* The list number shares the pack byte at 0x1a. */
                SysWork_GetStoryEvent()->listNumber = a + 1;
                GetSystemWork()->preLists &= ~(1 << a);
                if (GetSystemWork()->preLists == 0) {
                    work->scripts &= ~(1 << work->script);
                }
                Store_GetScriptPath(work->script, afterwardsPath);
                break;
            case SCRIPT_PRE_CARD:
                /* And for each card. */
                if (!(Store_ChooseScripts(1) & SCRIPT_PRE_CARD)) {
                    work->scripts &= ~(1 << work->script);
                }
                Store_GetScriptPath(work->script, afterwardsPath);
                break;
            case SCRIPT_CL_TT_1:
            case SCRIPT_CL_TT_2:
            case SCRIPT_CL_TT_3:
            case SCRIPT_CL_TU_1:
            case SCRIPT_CL_TU_2:
            case SCRIPT_CL_TU_3:
                ReferenceRoom_GiveCard(a);
                work->scripts &= ~(1 << work->script);
                ReferenceRoom_GetScriptPath(work->script, afterwardsPath);
                work->script++;
                break;
            default:
                Academy_GetScriptPath(work->script, afterwardsPath);
                work->scripts &= ~(1 << work->script);
                work->script++;
                break;
            }
            Ov000_RunScriptFile(afterwardsPath);
            work->step++;
        }
        break;
    case STEP_AFTERWARDS:
        if (Ov000_IsScriptDone() != 0) {
            if (work->scripts != 0) {
                work->step = STEP_START_AFTERWARDS;
            } else {
                LEAVE_PLACE();
                work->cameBack = 0;
            }
        }
        break;
    case STEP_PLACE_MENU:
        if (Ov000_IsMenuDone() != 0) {
            a = Ov000_GetMenuChoice();
            if (a == 3 || a == 0) {
                /* The player leaves the place. */
                switch (work->place) {
                case PLACE_STORE:
                    work->scripts = Store_ChooseScripts(1);
                    work->step = STEP_START_AFTERWARDS;
                    work->script = 0;
                    break;
                case PLACE_REFERENCE_ROOM:
                    work->scripts = ReferenceRoom_ChooseScripts(1);
                    work->step = STEP_START_AFTERWARDS;
                    work->script = 0;
                    break;
                default:
                    Ov000_HideWindow();
                    work->step++;
                    Ov000_ShowFinger(1);
                    break;
                }
            } else {
                FADE_OUT();
                work->step = STEP_FADE_OUT;
                Ov000_ShowFinger(1);
            }
        } else if (Ov000_IsScriptDone() != 0) {
            Ov000_HideWindow();
            work->step++;
            Ov000_ShowFinger(1);
        }
        break;
    case STEP_HIDE_WINDOW_2:
        if (Ov000_IsWindowMoving() == 0) {
            work->fade = 255;
            Ov000_ShowPlanes(SCREEN_SUB, PLANE_BG0);
            Ov000_AddBlendPlanes(SCREEN_SUB, PLANE_BG0, PLANE_BG1);
            work->step++;
        }
        break;
    case STEP_HIDE_PICTURE:
        a = work->fade - 16;
        if (a < 0) {
            a = 0;
        }
        Ov000_SetBlendWeights(SCREEN_SUB, a * 16 / 255, 16 - a * 16 / 255);
        work->fade = (u8)a;
        if (a == 0) {
            Ov000_ShowWindow();
            Ov000_HidePlanes(SCREEN_SUB, PLANE_BG0);
            work->step++;
        }
        break;
    case STEP_BACK_TO_MENU:
        if (Ov000_IsWindowMoving() == 0) {
            Ov013_OpenPlaceMenu(work->page);
            Ov000_DrawText(GameText_Get(TEXT_THIS_IS_THE_CAMPUS), 0);
            work->step = STEP_CHOOSE_PLACE;
        }
        break;
    case STEP_ROOM_MENU:
        if (work->timer >= 30) {
            roomMenus = gOv013_RoomMenus.entries;
            a = work->roomObject - 1;
            c = roomMenus.menus[a].size;
            if (c == -1) {
                FADE_OUT();
                work->step = STEP_FADE_OUT;
            } else {
                char *heading = Ov000_FillInNames(
                    GameText_Get(roomMenus.menus[a].heading + TEXT_ROOM_HEADINGS));

                Ov000_OpenMenu(c, heading, Ov000_FillInNames(
                    GameText_Get(roomMenus.menus[a].choices + TEXT_ROOM_CHOICES)), 1);
                work->step++;
            }
            work->timer = 0;
        }
        break;
    case STEP_ROOM_CHOICE:
        if (Ov000_IsMenuDone() != 0) {
            a = Ov000_GetMenuChoice();
            if (a != 0) {
                if (work->roomObject == 4) {
                    switch (a) {        /* the bed */
                    case 1:
                        Ov000_RunScriptFile(gOv013_PathSave);
                        work->step = STEP_ROOM_SCRIPT;
                        break;
                    case 2:
                        Ov000_RunScriptFile(gOv013_PathSleep);
                        work->step = STEP_ROOM_SCRIPT;
                        break;
                    }
                } else {
                    FADE_OUT();
                    work->step++;
                }
            } else {
                work->step = STEP_CHOOSE_PLACE;
            }
        }
        break;
    case STEP_FADE_OUT:
        if (Ov000_IsFadeOver() != 0) {
            done = 1;
        }
        break;
    case STEP_ROOM_SCRIPT:
        if (Ov000_IsScriptDone() != 0) {
            Ov000_DrawText(GameText_Get(TEXT_THIS_IS_YOUR_ROOM), 1);
            work->step = STEP_CHOOSE_PLACE;
        }
        break;
    case STEP_ROOM_WAIT:
        work->waitTimer++;
        if (work->waitTimer >= 30) {
            FADE_OUT();
            work->step = STEP_FADE_OUT;
        }
        break;
    }

    task = work->tasks;
    for (i = 0; (u32)i < 1; i++) {
        Ov000_DrawButton(task);
        task++;
    }
    Ov000_UpdateStory();
    SpriteList_Send(ENGINE_MAIN);
    SpriteList_Send(ENGINE_SUB);
    SpriteList_Clear(ENGINE_MAIN);
    SpriteList_Clear(ENGINE_SUB);
    Ov000_UpdateScreens();
    return done;
}

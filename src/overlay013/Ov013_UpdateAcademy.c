#include "game/ov013_core.h"

/* Before STEP_FADE_OUT, which ends the scene. */
#define FADE_OUT() \
    if (SYSTEM_WORK()->noFade == 0) { \
        func_ov000_021ab740(0, 16); \
    }
/* Back to the menu of places. */
#define LEAVE_PLACE() \
    func_ov000_021af420(); \
    work->step++;                       /* no use: the next step is set below */ \
    func_ov000_021aed18(1); \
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
    Ov000Task *task;
    char *path;

    data_ov000_021c73e4.flags |= 0x40;
    Ov013_ScrollBackgrounds();
    gOv013_Scene.work.scrollX -= FX(1) / 2;

    switch (gOv013_Scene.work.step) {
    case STEP_CHOOSE_PLACE:
        if (data_021040ac.result != 0) {
            /* Back from the shop, or from another scene that began in a place. */
            switch (data_021040ac.result - 1) {
            case PLACE_STORE:
            case PLACE_REFERENCE_ROOM:
                work->cameBack = 1;
                break;
            }
            Ov013_GoToPlace(data_021040ac.result - 1, 1);
            work->fade = 0;
            work->step = STEP_SHOW_PICTURE;
            data_021040ac.result = 0;
            break;
        }
        if (func_ov000_021ae48c() != 0) {
            a = func_ov000_021ae4ac();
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
                    func_ov000_021af420();
                    work->step++;
                }
            }
        }
        break;
    case STEP_HIDE_WINDOW:
        if (func_ov000_021af378() == 0) {
            work->fade = 255;
            func_ov000_021ab4bc(1, PLANE_BG0);
            func_ov000_021ab5d8(1, PLANE_BG0, PLANE_BG1);
            func_ov000_021ab688(1, 0, 16);
            work->step++;
        }
        break;
    case STEP_SHOW_PICTURE:
        a = work->fade - 16;
        if (a < 0) {
            a = 0;
        }
        b = 255 - a;
        func_ov000_021ab688(1, b * 16 / 255, 16 - b * 16 / 255);
        work->fade = (u8)a;
        if (a == 0) {
            work->step++;
        }
        break;
    case STEP_ARRIVE:
        func_ov000_021ab62c(1, PLANE_BG0, 0);
        func_0201c198(3);
        func_02019640(work->place + ACADEMY_FIRST_PLACE);
        func_ov000_021aed18(1);
        if (func_0201be98() != 0 || func_0201bf4c() != 0) {
            func_ov000_021b2198(0);
            func_0201c6a0();
            func_ov000_021b12a4(SCRIPT_WORK()->script);
            func_ov000_021aed18(0);
            work->storyShown = 1;
            work->step++;
            func_ov000_021af3f0();
        } else {
            path = 0;
            func_ov000_021b2198(1);
            func_ov000_021adc30(9);
            switch (work->place) {
            case PLACE_STORE:
                if (work->cameBack) {
                    work->scripts = 0;
                } else {
                    work->scripts = func_0201a5f4(0);
                }
                break;
            case PLACE_REFERENCE_ROOM:
                if (work->cameBack) {
                    work->scripts = 0;
                } else {
                    work->scripts = func_0201a84c(0);
                }
                break;
            default:
                if (!work->storyShown) {
                    path = gOv013_PathNoEvent;
                }
                break;
            }
            func_ov000_021aed18(0);
            if (path) {
                func_ov000_021b13b8(path);
            }
            func_ov000_021ab62c(1, PLANE_BG0, 0);
            work->script = 0;
            if (work->scripts != 0) {
                work->step = STEP_START_ARRIVAL;
                func_ov000_021af3f0();
            } else if (work->storyShown) {
                LEAVE_PLACE();
                work->storyShown = 0;
            } else if (Ov013_StartPlaceScript() == 0) {
                LEAVE_PLACE();
            } else {
                work->step = STEP_PLACE_MENU;
                func_ov000_021af3f0();
            }
        }
        break;
    case STEP_STORY:
        if (func_ov000_021b142c() != 0) {
            if (func_02018b48() != 0) {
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
        func_0201aaa0(work->script, arrivalPath);
        work->scripts &= ~(1 << work->script);
        work->script++;
        func_ov000_021b13b8(arrivalPath);
        work->step++;
        break;
    case STEP_ARRIVAL:
        if (func_ov000_021b142c() != 0) {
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
                while (!(SYSTEM_WORK()->preLists & (1 << a))) {
                    a++;
                }
                SCRIPT_WORK()->number = a + 1;
                SYSTEM_WORK()->preLists &= ~(1 << a);
                if (SYSTEM_WORK()->preLists == 0) {
                    work->scripts &= ~(1 << work->script);
                }
                func_0201a778(work->script, afterwardsPath);
                break;
            case SCRIPT_PRE_CARD:
                /* And for each card. */
                if (!(func_0201a5f4(1) & SCRIPT_PRE_CARD)) {
                    work->scripts &= ~(1 << work->script);
                }
                func_0201a778(work->script, afterwardsPath);
                break;
            case SCRIPT_CL_TT_1:
            case SCRIPT_CL_TT_2:
            case SCRIPT_CL_TT_3:
            case SCRIPT_CL_TU_1:
            case SCRIPT_CL_TU_2:
            case SCRIPT_CL_TU_3:
                func_0201a920(a);
                work->scripts &= ~(1 << work->script);
                func_0201a9d0(work->script, afterwardsPath);
                work->script++;
                break;
            default:
                func_0201aaa0(work->script, afterwardsPath);
                work->scripts &= ~(1 << work->script);
                work->script++;
                break;
            }
            func_ov000_021b13b8(afterwardsPath);
            work->step++;
        }
        break;
    case STEP_AFTERWARDS:
        if (func_ov000_021b142c() != 0) {
            if (work->scripts != 0) {
                work->step = STEP_START_AFTERWARDS;
            } else {
                LEAVE_PLACE();
                work->cameBack = 0;
            }
        }
        break;
    case STEP_PLACE_MENU:
        if (func_ov000_021ae48c() != 0) {
            a = func_ov000_021ae4ac();
            if (a == 3 || a == 0) {
                /* The player leaves the place. */
                switch (work->place) {
                case PLACE_STORE:
                    work->scripts = func_0201a5f4(1);
                    work->step = STEP_START_AFTERWARDS;
                    work->script = 0;
                    break;
                case PLACE_REFERENCE_ROOM:
                    work->scripts = func_0201a84c(1);
                    work->step = STEP_START_AFTERWARDS;
                    work->script = 0;
                    break;
                default:
                    func_ov000_021af420();
                    work->step++;
                    func_ov000_021aed18(1);
                    break;
                }
            } else {
                FADE_OUT();
                work->step = STEP_FADE_OUT;
                func_ov000_021aed18(1);
            }
        } else if (func_ov000_021b142c() != 0) {
            func_ov000_021af420();
            work->step++;
            func_ov000_021aed18(1);
        }
        break;
    case STEP_HIDE_WINDOW_2:
        if (func_ov000_021af378() == 0) {
            work->fade = 255;
            func_ov000_021ab4bc(1, PLANE_BG0);
            func_ov000_021ab5d8(1, PLANE_BG0, PLANE_BG1);
            work->step++;
        }
        break;
    case STEP_HIDE_PICTURE:
        a = work->fade - 16;
        if (a < 0) {
            a = 0;
        }
        func_ov000_021ab688(1, a * 16 / 255, 16 - a * 16 / 255);
        work->fade = (u8)a;
        if (a == 0) {
            func_ov000_021af3f0();
            func_ov000_021ab4ec(1, PLANE_BG0);
            work->step++;
        }
        break;
    case STEP_BACK_TO_MENU:
        if (func_ov000_021af378() == 0) {
            Ov013_OpenPlaceMenu(work->page);
            func_ov000_021add44(func_0202c0c0(TEXT_THIS_IS_THE_CAMPUS), 0);
            work->step = STEP_CHOOSE_PLACE;
        }
        break;
    case STEP_ROOM_MENU:
        if (work->timer >= 30) {
            roomMenus = data_ov013_021cb7b4;
            a = work->roomObject - 1;
            c = roomMenus.menus[a].size;
            if (c == -1) {
                FADE_OUT();
                work->step = STEP_FADE_OUT;
            } else {
                char *heading = func_ov000_021b1e40(
                    func_0202c0c0(roomMenus.menus[a].heading + TEXT_ROOM_HEADINGS));

                func_ov000_021ae394(c, heading, func_ov000_021b1e40(
                    func_0202c0c0(roomMenus.menus[a].choices + TEXT_ROOM_CHOICES)), 1);
                work->step++;
            }
            work->timer = 0;
        }
        break;
    case STEP_ROOM_CHOICE:
        if (func_ov000_021ae48c() != 0) {
            a = func_ov000_021ae4ac();
            if (a != 0) {
                if (work->roomObject == 4) {
                    switch (a) {        /* the bed */
                    case 1:
                        func_ov000_021b13b8(gOv013_PathSave);
                        work->step = STEP_ROOM_SCRIPT;
                        break;
                    case 2:
                        func_ov000_021b13b8(gOv013_PathSleep);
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
        if (func_ov000_021ab6cc() != 0) {
            done = 1;
        }
        break;
    case STEP_ROOM_SCRIPT:
        if (func_ov000_021b142c() != 0) {
            func_ov000_021add44(func_0202c0c0(TEXT_THIS_IS_YOUR_ROOM), 1);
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
        func_ov000_021ac72c(task);
        task++;
    }
    func_ov000_021b1ab4();
    func_02005e20(ENGINE_MAIN);
    func_02005e20(ENGINE_SUB);
    func_02005ca0(ENGINE_MAIN);
    func_02005ca0(ENGINE_SUB);
    func_ov000_021ab8f8();
    return done;
}

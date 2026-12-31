/* What the player does while the map waits for a choice. */
#include "../game/ov011_core.h"

/* The player goes to the chosen area; if it is there already the view changes at once. */
void Ov011_GoToArea(void) {
    MapScene *scene = &gOv011_MapScene;
    MapWork *map = &gOv011_Map;

    scene->work.step = STEP_WALK_TO_AREA;
    if (scene->work.area != scene->work.playerArea) {
        Ov011_StartWalking();
    } else {
        map->step = STEP_ZOOM_IN;
    }
}

/* Goes to the chosen area, or to what the radar has found; returns 0 if there is nothing yet. */
int Ov011_ConfirmChoice(void) {
    MapWork *map = &gOv011_Map;

    switch (gOv011_MapScene.work.view) {
    case VIEW_ISLAND:
        if (map->area != 0 && map->area == map->highlight) {
            if (map->area != map->playerArea) {
                Ov011_ScrollToPlayer();
            }
            map->viewTimer = 0;
            Ov011_GoToArea();
            map->confirmed = 1;
            return 1;
        }
        break;
    case VIEW_AREA:
        if (map->signal == SIGNAL_FOUND && map->keyScrollX == 0 && map->keyScrollY == 0
                && map->pathSlot == map->targetSlot) {
            map->step = STEP_CONFIRMED;
            if (Ov011_HasPath() == 0) {
                Ov011_FindPathToSlot(map->targetSlot);
            }
            if (Ov011_HasPath() != 0) {
                Ov011_StartWalking();
                Ov011_ScrollToPlayer();
            }
            map->partOfDay = SysWork_GetPartOfDay();
            map->confirmed = 1;
            return 1;
        }
        break;
    }
    return 0;
}

void Ov011_LeaveArea(void) {
    gOv011_MapScene.work.busy = 1;
    gOv011_MapScene.work.viewTimer = 0;
    gOv011_MapScene.work.step = STEP_LEAVE_AREA;
}

#define KEY_SPEED FX(3)
#define KEY_FRAMES 10               /* the target needs these to stop */
#define LEAVE_FRAMES 30

/* The keys choose an area on the island and move the target in an area; A leads to the buttons, and
 * B back. Then come a double touch and the buttons themselves. */
void Ov011_ReadInput(void) {
    MapWork *map = &gOv011_Map;

    if (gOv011_MapScene.work.confirmed) {
        return;
    }
    if (map->phase != PHASE_CHOOSING) {
        return;
    }
    if (map->step) {
        return;
    }
    if (Ov011_GetGoalStep()) {
        return;
    }
    if (!Ov011_IsMapScriptIdle()) {
        return;
    }
    if (map->storyFollows) {
        return;
    }
    if (Ov011_HasNewHighlight()) {
        return;
    }
    if (Ov011_IsPenDown()) {
        map->menuButton = 0;
        map->keyScrollY = 0;
        map->keyScrollX = 0;
    } else {
        int value;                  /* the area, or the state of a button: one, to match */
        NextAreas nextAreas = gOv011_NextAreas;

        if (map->menuButton) {
            int count = BUTTONS - (map->view == VIEW_ISLAND);

            if (gKeys.pressed & KEY_A) {
                Ov000_SetButtonChosen(&map->buttons[map->menuButton - 1], 1);
            } else if (gKeys.pressed & KEY_B) {
                map->menuButton = 0;
                PLAY_SOUND(SOUND_UNABLE);
            } else if (gKeys.pressed & (KEY_UP | KEY_LEFT)) {
                do {
                    u32 current = map->menuButton;

                    if (current <= 1) {
                        map->menuButton = BUTTONS;
                    } else {
                        map->menuButton = current - 1;
                    }
                } while (!Ov000_IsButtonActive(&map->buttons[map->menuButton - 1]));
                PLAY_SOUND(SOUND_CURSOR);
            } else if (gKeys.pressed & (KEY_DOWN | KEY_RIGHT)) {
                do {
                    u32 current = map->menuButton;

                    if (current >= count) {
                        map->menuButton = 1;
                    } else {
                        map->menuButton = current + 1;
                    }
                } while (!Ov000_IsButtonActive(&map->buttons[map->menuButton - 1]));
                PLAY_SOUND(SOUND_CURSOR);
            }
            {
                int i;

                for (i = 0; i < count; i++) {
                    value = 0;
                    if (i == map->menuButton - 1) {
                        value = BUTTON_PRESSED;
                    }
                    Ov000_SetButtonState(&map->buttons[i], value);
                }
            }
        } else if (gKeys.pressed & KEY_A) {
            if (!map->scriptScene) {
                map->menuButton = 1;
                PLAY_SOUND(SOUND_DECIDE);
            }
        } else if (gKeys.pressed & KEY_B) {
            if (!map->scriptScene) {
                if (Ov000_IsButtonActive(&map->buttons[BUTTON_BACK])) {
                    Ov000_SetButtonState(&map->buttons[BUTTON_BACK], BUTTON_PRESSED);
                    Ov000_SetButtonChosen(&map->buttons[BUTTON_BACK], 1);
                    Ov011_LeaveArea();
                }
                PLAY_SOUND(SOUND_UNABLE);
            }
        } else {
            switch (map->view) {
            case VIEW_ISLAND:
                value = map->area;
                if (!value && (gKeys.pressed
                        & (KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT))) {
                    map->area = AREA_CENTRE;
                    map->updateChoice = 1;
                    PLAY_SOUND(SOUND_CURSOR);
                } else if (gKeys.pressed & KEY_UP) {
                    map->area = (nextAreas.next - 1)[value][NEXT_UP];
                    map->updateChoice = 1;
                    PLAY_SOUND(SOUND_CURSOR);
                } else if (gKeys.pressed & KEY_DOWN) {
                    map->area = (nextAreas.next - 1)[value][NEXT_DOWN];
                    map->updateChoice = 1;
                    PLAY_SOUND(SOUND_CURSOR);
                } else if (gKeys.pressed & KEY_RIGHT) {
                    map->area = (nextAreas.next - 1)[value][NEXT_RIGHT];
                    map->updateChoice = 1;
                    PLAY_SOUND(SOUND_CURSOR);
                } else if (gKeys.pressed & KEY_LEFT) {
                    map->area = (nextAreas.next - 1)[value][NEXT_LEFT];
                    map->updateChoice = 1;
                    PLAY_SOUND(SOUND_CURSOR);
                }
                break;
            case VIEW_AREA: {
                int timerX = map->keyTimerX, timerY = map->keyTimerY;
                u32 keys;

                timerX--;
                if (timerX < 0) {
                    timerX = 0;
                }
                timerY--;
                if (timerY < 0) {
                    timerY = 0;
                }
                keys = gKeys.held;
                if (keys & KEY_UP) {
                    map->target.y -= KEY_SPEED;
                    map->keyScrollY = -KEY_SPEED;
                    timerY = KEY_FRAMES;
                } else if (keys & KEY_DOWN) {
                    map->target.y += KEY_SPEED;
                    map->keyScrollY = KEY_SPEED;
                    timerY = KEY_FRAMES;
                } else {
                    map->target.y += map->keyScrollY * timerY / KEY_FRAMES;
                    if (timerY == 0) {
                        map->keyScrollY = 0;
                    }
                }
                keys = gKeys.held;
                if (keys & KEY_RIGHT) {
                    map->target.x += KEY_SPEED;
                    map->keyScrollX = KEY_SPEED;
                    timerX = KEY_FRAMES;
                } else if (keys & KEY_LEFT) {
                    map->target.x -= KEY_SPEED;
                    map->keyScrollX = -KEY_SPEED;
                    timerX = KEY_FRAMES;
                } else {
                    map->target.x += map->keyScrollX * timerX / KEY_FRAMES;
                    if (timerX == 0) {
                        map->keyScrollX = 0;
                    }
                }
                if (timerX == 0 && timerY == 0) {
                    Ov011_SnapTargetToSlot();
                    if (map->targetMoved) {
                        Ov011_ChooseSpot(1);
                        map->targetMoved = 0;
                    }
                } else {
                    map->targetMoved = 1;
                }
                map->keyTimerX = timerX;
                map->keyTimerY = timerY;
                {
                    u32 area = map->area;
                    int width, height, minX, minY;

                    width = FX(AREA_WIDTH(area) * 8);
                    height = FX(AREA_HEIGHT(area) * 8);
                    minX = 0;
                    minY = minX;
                    switch (map->view) {
                    case VIEW_AREA:
                        if (area == AREA_NORTH) {
                            if (!SYSTEM_WORK()->northOpen) {
                                minX = 0;
                                minY = FX(NORTH_LIMIT);
                            }
                        }
                        break;
                    }
                    if (map->target.x < minX) {
                        map->target.x = minX;
                    } else if (map->target.x > width - FX(1)) {
                        map->target.x = width - FX(1);
                    }
                    if (map->target.y < minY) {
                        map->target.y = minY;
                    } else if (map->target.y > height - FX(1)) {
                        map->target.y = height - FX(1);
                    }
                    map->freeScroll = 0;
                }
                break;
            }
            }
        }
    }

    if (Touch_IsDoubleTapped()) {
        if (!Ov011_GetTouchedSpot()) {
            return;
        }
        if (Ov011_GetTouchedButton()) {
            return;
        }
        if (Ov011_HasNewHighlight()) {
            return;
        }
        if (!Ov011_ConfirmChoice()) {
            return;
        }
        PLAY_SOUND(SOUND_DECIDE);
        return;
    }
    if (map->busy) {
        return;
    }
    if (Ov000_IsButtonChosen(&map->buttons[BUTTON_WALK])) {
        map->busy = 1;
        if (!Ov011_ConfirmChoice()) {
            Ov000_ClearButtonChosen(&map->buttons[BUTTON_WALK]);
            map->busy = 0;
            PLAY_SOUND(SOUND_UNABLE);
        } else {
            PLAY_SOUND(SOUND_DECIDE);
        }
    } else if (Ov000_IsButtonChosen(&map->buttons[BUTTON_BACK])) {
        Ov011_LeaveArea();
        PLAY_SOUND(SOUND_UNABLE);
    } else if (Ov000_IsButtonChosen(&map->buttons[BUTTON_DORM])) {
        map->busy = 1;
        map->leaveDelay = LEAVE_FRAMES;
        map->step = STEP_LEAVE_MAP;
        if (map->view == VIEW_AREA && Ov011_GetSpot()) {
            Ov011_EndHighlight();
        }
        Ov011_StopHighlight();
        PLAY_SOUND(SOUND_DECIDE);
    } else if (Ov000_IsButtonChosen(&map->buttons[BUTTON_PDA])) {
        map->busy = 1;
        if (map->view == VIEW_AREA && Ov011_GetSpot()) {
            Ov011_EndHighlight();
        }
        PLAY_SOUND(SOUND_DECIDE);
        map->step = STEP_CONFIRMED;
    } else if (Ov000_IsButtonChosen(&map->buttons[BUTTON_DISK])) {
        map->busy = 1;
        if (map->view == VIEW_AREA && Ov011_GetSpot()) {
            Ov011_EndHighlight();
        }
        PLAY_SOUND(SOUND_DECIDE);
        map->step = STEP_CONFIRMED;
    }
}

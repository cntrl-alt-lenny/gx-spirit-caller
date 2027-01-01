struct Ov002Dialog;
#include "game/scene2d.h"
#include "game/ov002_view.h"
#include "game/ov002_dialog.h"
#include "game/ov002_field_selection.h"

/* Declared const here only. A writable declaration changes which selection bits
 * are reloaded after the menu update. Ov002_StartScreenCommand writes this record. */
extern const Ov002BoardSelection gOv002_BoardView_MarkersBase;
extern void Touch_GetPoint(int *, int *);
extern void Touch_GetStartPoint(int *, int *);
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);
extern void CardText_TurnPage(void);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int busy(void) {
    return gOv002_DuelScene.inputDelay > 0;
}

/* One step of the menu of actions for the card under the cursor. A new card under the cursor
 * rebuilds it. While the menu is off, only the board buttons light up. A chosen action blinks until
 * `timer` runs out and is then recorded. Otherwise it reads the board buttons, then touch or keys. */
void Ov002_UpdateActionMenu(Ov002ActionMenu *menu) {
    if (menu->active != 0) {
        Ov002Selection selection = gOv002_BoardView_MarkersBase.cursor;
        if (menu->selection.raw != gOv002_BoardView_MarkersBase.cursor.raw) {
            menu->selection = selection;
            menu->current = -1;
            Ov002_BuildActionMenu(menu,
                    Ov002_GetSelectionActionMask(gOv002_BoardView_MarkersBase.cursor.location.player,
                    gOv002_BoardView_MarkersBase.cursor.location.area,
                    gOv002_BoardView_MarkersBase.cursor.location.index));
            {
                int delay = gOv002_DuelScene.inputDelay;
                if (delay < 1) {
                    delay = 1;
                }
                gOv002_DuelScene.inputDelay = delay;
            }
        }
    }
    menu->hover = -1;
    if (menu->active == 0) {
        int x, y;
        /* A switch here and below, not an if: the build depends on it. */
        switch (busy()) {
        case 0:
            break;
        default:
            return;
        }
        if (Touch_IsHeld()) {
            Touch_GetPoint(&x, &y);
            menu->hover = Ov002_HitTestBoardButtons(menu, x, y);
            return;
        }
        if (gKeys.held & 2) {
            menu->hover = 3;
            return;
        }
        if (gKeys.held & 1) {
            menu->hover = 2;
        }
        return;
    }
    if (menu->timer > 0) {
        int value;
        if (--menu->timer != 0) {
            return;
        }
        value = menu->actions[menu->current];
        if (value < 0) {
            return;
        }
        if (value >= 13) {
            return;
        }
        Ov002_RecordSelectedAction(menu->selection.location.player, menu->selection.location.area,
                menu->selection.location.index, value);
        Ov002_SetActionMenuActive(menu, 0);
        gOv002_DuelScene.inputState = 0;
        return;
    }
    menu->pressed = 0;
    switch (busy()) {
    case 0:
        break;
    default:
        return;
    }
    if (Ov002_DoesDialogCaptureInput(&gOv002_Dialog)) {
        return;
    }
    if (Touch_IsHeld() || Touch_IsReleased()) {
        int x, y;
        Touch_GetStartPoint(&x, &y);
        menu->hover = Ov002_HitTestBoardButtons(menu, x, y);
        if (menu->hover >= 0) {
            Touch_GetPoint(&x, &y);
            if (menu->hover == Ov002_HitTestBoardButtons(menu, x, y)) {
                menu->pressed = 1;
                if (Touch_IsReleased()) {
                    switch (menu->hover) {
                    case 0:
                        Ov002_ToggleCardText(menu);
                        break;
                    case 1:
                        CardText_TurnPage();
                        break;
                    case 4:
                        Ov002_CancelFieldSelection(menu);
                        break;
                    }
                }
            }
        }
    }
    if (gOv002_DuelScene.inputState == 1) {
        int old = menu->current;
        if (Touch_IsHeld() || Touch_IsReleased()) {
            int x, y;
            Touch_GetStartPoint(&x, &y);
            if (Ov002_HitTestActionMenu(menu, x, y) >= 0) {
                int hit;
                Touch_GetPoint(&x, &y);
                hit = Ov002_HitTestActionMenu(menu, x, y);
                if (hit == 0 && menu->count != 0) {
                    switch (menu->actions[0]) {
                    case 0:
                    case 1:
                        hit = 1;
                        break;
                    }
                }
                if (hit >= 0) {
                    menu->current = hit - 1;
                    if (menu->current >= 0) {
                        menu->pressed = 1;
                        if (Touch_IsReleased()) {
                            Ov002_PressActionButton(menu, menu->current);
                            return;
                        }
                    }
                } else {
                    gOv002_DuelScene.inputState = 0;
                }
            }
        } else if (gKeys.repeated & 0x60) {
            int i;
            for (i = 0; i < 3; i++) {
                menu->current = (menu->current + 2) % ACTION_BUTTONS;
                if (menu->actions[menu->current] >= 0) {
                    break;
                }
            }
        } else if (gKeys.repeated & 0x90) {
            int i;
            if (menu->current < 0) {
                menu->current = 0;
            }
            for (i = 0; i < 3; i++) {
                menu->current = (menu->current + 1) % ACTION_BUTTONS;
                if (menu->actions[menu->current] >= 0) {
                    break;
                }
            }
        } else if (gKeys.pressed & 1) {
            if (menu->current < 0) {
                menu->current = 0;
            }
            Ov002_PressActionButton(menu, menu->current);
        } else if (gKeys.pressed & 2) {
            int delay;
            gOv002_DuelScene.inputState = 0;
            delay = gOv002_DuelScene.inputDelay;
            if (delay < 4) {
                delay = 4;
            }
            gOv002_DuelScene.inputDelay = delay;
            Sound_PlayEffect(0x42, -1, 0, 1);
        }
        if (old != menu->current) {
            menu->changed = 2;
            Sound_PlayEffect(0x38, -1, 0, 3);
        }
    }
}

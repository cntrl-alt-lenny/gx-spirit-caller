#include "game/ov002_position.h"
#include "../game/ov002_oam.h"
#include "../game/ov002_dialog.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_view.h"
#include "../game/scene2d.h"

extern int Ov002_GetDialogTop(Ov002Dialog *dialog);
extern void Ov002_GetDialogButtonCentre(Ov002Point *out, Ov002DialogButton *button);
extern void Ov002_GetDialogChoicePosition(Ov002Point *out, Ov002Dialog *dialog, int index);
extern void Ov002_LoadDialogCursor(Ov002Dialog *cursor);

/* Where Ov002_LoadDialogCursor puts the pictures, in bytes. A sprite counts tiles in steps of 128. */
enum { CURSOR_TILES = 0xb980, ICON_CURSOR_TILES = 0xc980, CURSOR_FRAME_SIZE = 512 };

static inline void setCursorSprite(Sprite *sprite, int x, int y, int tiles) {
    sprite->attr01 = ATTR01_X(x) | (ATTR01_Y(y) | ATTR01_32X32);
    sprite->attr2 = tiles / 128 | ATTR2_PALETTE(10);
}

static inline int isPressed(Ov002DialogButton *button) {
    if (button->active && button->pressTicks) {
        return 1;
    }
    return 0;
}

typedef struct { Ov002Point choice, button; Sprite sprite; } CursorParts;

/* Draws the cursor of an open dialogue. The phase prompt also marks the current phase; the type,
 * attribute and die prompts mark the chosen icon and, with total set, the one in mask. */
void Ov002_DrawDialogCursor(Ov002Dialog *dialog) {
    CursorParts parts;
    Ov002Point centre;
    int frameOrWidth, height;

    if (dialog->fade < DIALOG_TEXT_FADE) {
        return;
    }
    if (dialog->opening) {
        Ov002_LoadDialogCursor(dialog);
    }
    if (gOv002_DuelScene.inputState != 2) {
        return;
    }
    if (dialog->mode == PROMPT_PHASE) {
        int y = Ov002_GetDialogTop(dialog) + dialog->row * 8;
        int x = TURN.phase * 4 + 4;

        setCursorSprite(&parts.sprite, x * 8, y, CURSOR_TILES);
        NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &parts.sprite, 1);
        if (dialog->selection < 0) {
            return;
        }
        if (Touch_IsHeld() && !dialog->buttons[dialog->selection].highlight) {
            return;
        }
        {
            Ov002DialogButton *button = &dialog->buttons[dialog->selection];
            int pressed = isPressed(button);

            if (pressed) {
                frameOrWidth = !(dialog->buttons[dialog->selection].pressTicks & 4);
            } else {
                frameOrWidth = dialog->buttons[dialog->selection].highlight;
            }
        }
        {
            Ov002Point position;

            Ov002_GetDialogButtonCentre(&position, &dialog->buttons[dialog->selection]);
            parts.button = position;
        }
        {
            int y = parts.button.y + Ov002_GetDialogTop(dialog) - 16;
            int x = parts.button.x - 16;

            setCursorSprite(&parts.sprite, x, y,
                    (frameOrWidth + 1) * CURSOR_FRAME_SIZE + CURSOR_TILES);
        }
        NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &parts.sprite, 1);
        return;
    }
    switch (dialog->mode) {
    case PROMPT_TYPE:
    case PROMPT_ATTRIBUTE:
    case PROMPT_DIE:
        if (dialog->invalid) {
            break;
        }
        {
            Ov002Point position;

            Ov002_GetDialogChoicePosition(&position, dialog, dialog->index);
            parts.choice = position;
        }
        {
            int y = parts.choice.y + Ov002_GetDialogTop(dialog) - 16;
            int x = parts.choice.x - 16;

            setCursorSprite(&parts.sprite, x, y, ICON_CURSOR_TILES);
        }
        NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &parts.sprite, 1);
        if (dialog->total) {
            int i;

            for (i = 0; i < 20; i++) {
                if (dialog->mask & (1 << (i + 1))) {
                    break;
                }
            }
            {
                Ov002Point position;

                Ov002_GetDialogChoicePosition(&position, dialog, i);
                parts.choice = position;
            }
            {
                int y = parts.choice.y + Ov002_GetDialogTop(dialog) - 16;
                int x = parts.choice.x - 16;

                parts.sprite.attr01 = (parts.sprite.attr01 & 0xfe00ff00) | ATTR01_Y(y) |
                        ATTR01_X(x);
            }
            NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &parts.sprite, 1);
        }
        break;
    case PROMPT_RESULT:
        return;
    }
    if (dialog->mode < 0 && dialog->cursor != 1) {
        return;
    }
    if (dialog->selection < 0) {
        return;
    }
    if (Touch_IsHeld() && !dialog->buttons[dialog->selection].highlight) {
        return;
    }
    frameOrWidth = dialog->mode == PROMPT_POSITION ? 48 : 32;
    height = dialog->mode == PROMPT_POSITION || dialog->mode == PROMPT_PHASE ? 32 : 24;
    {
        Ov002Point position;

        Ov002_GetDialogButtonCentre(&position, &dialog->buttons[dialog->selection]);
        centre = position;
    }
    {
        int tile = ((!(gSharedState.frame & 16) << 10) + CURSOR_TILES) / 128;
        int y = centre.y + Ov002_GetDialogTop(dialog) - height / 2 - 1;
        int x = centre.x - frameOrWidth / 2 - 1;

        parts.sprite.attr01 = ATTR01_X(x) | (ATTR01_Y(y) | ATTR01_64X32);
        parts.sprite.attr2 = tile | ATTR2_PALETTE(10);
    }
    NNS_G2dEntryOamManagerOam(&gOv002_BoardOamManager, &parts.sprite, 1);
}

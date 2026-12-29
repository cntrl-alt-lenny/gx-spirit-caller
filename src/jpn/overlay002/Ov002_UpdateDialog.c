#include "../game/ov002_view.h"
#include "../game/ov002_turn_view.h"
#include "../game/ov002_fusion_rules.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_request.h"
#include "../game/scene2d.h"

struct Ov002Rewards;
#include "../game/ov002_dialog.h"

extern int Ov002_GetDisplayedListSelectionOrder(Ov002Dialog *dialog, int index);
/* The press animation must reach its last tick before the answer is returned. */
static inline int ready(Ov002DialogButton *button) {
    return button->active && button->pressTicks;
}

static inline int waiting(Ov002DialogButton *button) {
    if (button->active && button->pressTicks) {
        if (button->pressTicks < DIALOG_PRESS_TICKS) {
            return 1;
        }
    }
    return 0;
}

#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)
#define REG_DB_WINOUT (*(volatile u16 *)0x0400104a)

static inline int busy(void) {
    return gOv002_DuelScene.inputDelay > 0;
}

void Ov002_UpdateDialog(Ov002Dialog *dialog) {
    int i;
    int updated;
    Ov002DialogButton *button;

    if (!dialog->active) {
        return;
    }
    dialog->invalid = 0;
    if (dialog->closing && !dialog->fade) {
        u32 planes = (REG_DB_DISPCNT & 0x1f00) >> 8;
        REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0x1f00) | ((planes & ~DIALOG_LAYERS) << 8);
        REG_DB_WINOUT = (REG_DB_WINOUT & ~0x3f) | 0x3f;
        {
            u32 display = (REG_DB_DISPCNT & 0xe000) >> 13;
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~0xe000) | ((display & ~2) << 13);
        }
        gOv002_DuelScene.inputState = 0;
        dialog->active = 0;
        if (dialog->list.cardIds) {
            Memory_FreeBlock(dialog->list.cardIds);
            dialog->list.cardIds = 0;
        }
        if (dialog->list.entries) {
            Memory_FreeBlock(dialog->list.entries);
            dialog->list.entries = 0;
        }
        if (dialog->mode == PROMPT_RITUAL) {
            Ov002_OpenDialog(dialog, PROMPT_REMAINING_LEVEL, 0, dialog->bits);
            return;
        }
        if (dialog->mode == PROMPT_RESULT) {
            for (i = 0; i < dialog->count; i++) {
                Ov002_MarkDuelBonusSeen(dialog->ids[i] - 4);
            }
        }
        return;
    }
    updated = 0;
    if (dialog->options > 0) {
        button = dialog->buttons;
        do {
            Ov002_UpdateDialogButton(button);
            updated++;
            button++;
        } while (updated < dialog->options);
    }
    if (dialog->closing) {
        dialog->fade -= dialog->fade > 0;
    } else if (Ov002_IsDialogVisible(dialog)) {
        if (dialog->mode == PROMPT_RESULT) {
            dialog->fade += dialog->fade < 12;
        } else {
            dialog->fade += dialog->fade < 16;
        }
        if (Ov002_IsDialogBlocking(dialog)) {
            gOv002_DuelScene.inputState = 2;
        }
    } else {
        dialog->fade -= dialog->fade > 4;
        gOv002_DuelScene.inputState = 0;
    }
    switch (dialog->mode) {
    case PROMPT_HAND:
        if (!Ov002_GetSecondReplyValue()) {
            Ov002_RequestDialogClose(dialog);
        }
        return;
    case PROMPT_REMAINING_LEVEL:
        if (!Ov002_GetRemainingRitualLevel()) {
            Ov002_RequestDialogClose(dialog);
        }
        return;
    }
    switch (busy()) {
    case 0: {
        if (Ov002_DoesDialogCaptureInput(dialog) && (Touch_IsHeld() || Touch_IsReleased())) {
            gOv002_DuelScene.inputState = 2;
            Ov002_HandleDialogTouch(dialog);
        } else if (gOv002_DuelScene.inputState == 2) {
            Ov002_HandleDialogKeys(dialog);
        }
    }
    }
    switch (dialog->mode) {
    case PROMPT_RESULT:
        Ov002_UpdateDuelResults(&dialog->rewards);
    case PROMPT_MESSAGE:
    case PROMPT_YES_NO:
    case PROMPT_REPLY:
    case PROMPT_PHASE:
    case PROMPT_POSITION:
    case PROMPT_COIN:
    case PROMPT_RITUAL:
        for (i = 0; i < dialog->options; i++) {
            if (ready(&dialog->buttons[i])) {
                if (waiting(&dialog->buttons[i])) {
                    return;
                }
                data_ov002_022d008c.dialogResult = dialog->buttons[i].value;
                Ov002_RequestDialogClose(dialog);
                return;
            }
        }
        break;
    case PROMPT_OPTIONS:
    case PROMPT_TYPE:
    case PROMPT_ATTRIBUTE:
    case PROMPT_DIE:
        for (i = 0; i < dialog->options; i++) {
            if (ready(&dialog->buttons[i])) {
                if (waiting(&dialog->buttons[i])) {
                    return;
                }
                switch (i) {
                case 0:
                    dialog->index = (dialog->index + dialog->count - 1) % dialog->count;
                    Ov002_DrawDialogChoice(dialog, dialog->index);
                    break;
                case 1:
                    Ov002_ConfirmDialogChoice(dialog);
                    break;
                case 2:
                    dialog->index = (dialog->index + 1) % dialog->count;
                    Ov002_DrawDialogChoice(dialog, dialog->index);
                    break;
                }
                return;
            }
        }
        break;
    case 10:
        for (i = 0; i < dialog->options; i++) {
            if (ready(&dialog->buttons[i])) {
                if (waiting(&dialog->buttons[i])) {
                    return;
                }
                switch (i) {
                case 0:
                    dialog->index -= (unsigned char)(((u16)(dialog->bits >> 16) & 0xf0) >> 4);
                    dialog->index = dialog->index > (int)((u16)(dialog->bits >> 16) & 15) ?
                            dialog->index : ((u16)(dialog->bits >> 16) & 15);
                    Ov002_DrawDialogChoice(dialog, dialog->index);
                    break;
                case 1:
                    Ov002_ConfirmDialogChoice(dialog);
                    break;
                case 2: {
                    int value = dialog->index + (unsigned char)(((u16)(dialog->bits >> 16) &
                            0xf0) >> 4);
                    int limit;
                    dialog->index = value;
                    limit = (unsigned char)((u16)(dialog->bits >> 16) >> 8);
                    dialog->index = value > limit ? limit : value;
                }
                    Ov002_DrawDialogChoice(dialog, dialog->index);
                    break;
                }
                return;
            }
        }
        break;
    }
    if (dialog->mode < 0) {
        for (i = 0; i < dialog->options; i++) {
            if (ready(&dialog->buttons[i])) {
                if (waiting(&dialog->buttons[i])) {
                    return;
                }
                switch (i) {
                case 0:
                    Ov002_ConfirmDialogChoice(dialog);
                    break;
                case 1:
                case 2: {
                    int value = Ov002_GetDisplayedListSelectionOrder(dialog, dialog->index);
                    dialog->cursor = 0;
                    if (value) {
                        Ov002_RemoveListSelection(value);
                        dialog->total--;
                    } else if (dialog->total < Ov002_GetListSelectionLimit()) {
                        int next;
                        int entry = dialog->list.entries[dialog->index].word;
                        dialog->total++;
                        Ov002_SetListSelectionOrder(entry, dialog->total);
                        if (dialog->total == Ov002_GetListSelectionLimit()) {
                            dialog->selection = 0;
                            dialog->cursor = 1;
                        } else {
                            next = dialog->index + 1;
                            if (next < Ov002_GetCardListCount() &&
                                    !Ov002_GetDisplayedListSelectionOrder(dialog, next)) {
                                dialog->index++;
                            }
                        }
                    }
                    Ov002_DrawDialogChoice(dialog, dialog->index);
                    break;
                }
                }
                return;
            }
        }
    }
}

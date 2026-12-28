#include "../game/ov002_dialog.h"

extern void Touch_GetPoint(int *out_a, int *out_b);
extern unsigned int Touch_IsPressed(void);
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Ov002_HitTestDialogButton(Ov002DialogButton *button, int x, int y);
extern void Ov002_PressDialogButton(Ov002DialogButton *button);
extern int Ov002_IsDialogChoiceEnabled(Ov002Dialog *dialog, int index);
extern void Ov002_DrawDialogChoice(Ov002Dialog *dialog, int index);
extern int Ov002_GetDialogTop(Ov002Dialog *dialog);
extern void Ov002_HandleCardListTouch(Ov002Dialog *dialog);
typedef struct { int v[2]; } Pair;
extern Pair gOv002_ResultTouchRowY;

void Ov002_HandleDialogTouch(Ov002Dialog *dialog) {
    int x, y;
    int oldIndex, oldSelection;
    int i, spacing;
    int j;

    if (dialog->mode < 0) {
        Ov002_HandleCardListTouch(dialog);
        return;
    }
    oldIndex = dialog->index;
    oldSelection = dialog->selection;
    Touch_GetPoint(&x, &y);
    y -= Ov002_GetDialogTop(dialog);
    switch (dialog->mode) {
    case PROMPT_OPTIONS:
        if (Touch_IsPressed() && y >= dialog->row * 8 && y < dialog->row * 8 + 16) {
            spacing = dialog->count < 4 ? 64 : 42;
            {
                int left = spacing * dialog->index + 32;
                if (x >= left && x < left + 64) {
                    break;
                }
            }
            for (i = dialog->index + 1; i < dialog->count; i++) {
                int left = i * spacing + 32;
                if (x >= left && x < left + 64) {
                    Ov002_DrawDialogChoice(dialog, i);
                    dialog->index = i;
                    break;
                }
            }
            for (i = dialog->index - 1; i >= 0; i--) {
                int left = i * spacing + 32;
                if (x >= left && x < left + 64) {
                    Ov002_DrawDialogChoice(dialog, i);
                    dialog->index = i;
                    break;
                }
            }
        }
        break;
    case PROMPT_TYPE: {
        int top = dialog->row * 8;
        if (y >= top && y < top + 32) {
            if (x >= 48 && x < 208 && (x - 48) % 16 != 0 && (y - top) % 16 != 0) {
                i = (y - top) / 16 * 10 + (x - 48) / 16;
                if (dialog->index != i) {
                    Ov002_DrawDialogChoice(dialog, i);
                }
                dialog->index = i;
            } else {
                dialog->invalid = 1;
            }
        }
    }
        break;
    case PROMPT_ATTRIBUTE:
    case PROMPT_DIE:
        if (y >= dialog->row * 8 && y < dialog->row * 8 + 16) {
            if (x >= 52 && x < 196 && (x - 52) % 24 < 20) {
                i = (x - 52) / 24;
                if (dialog->index != i) {
                    Ov002_DrawDialogChoice(dialog, i);
                }
                dialog->index = i;
            } else {
                dialog->invalid = 1;
            }
        }
        break;
    case PROMPT_RESULT: {
        Pair positions = gOv002_ResultTouchRowY;
        for (i = 0; i < 2; i++) {
            if (y >= positions.v[i] && y < positions.v[i] + 16) {
                oldIndex = i + 1;
                dialog->index = oldIndex;
            }
        }
        if (dialog->showResultScroll && x >= 224 && x < 240 && y >= 32 && y < 105) {
            oldIndex = 3;
            dialog->index = oldIndex;
            if (y < 40) {
                dialog->scroll = 0;
            } else if (y > 98) {
                dialog->scroll = dialog->count * 16 - 104;
            } else {
                dialog->scroll = (y - 40) * (dialog->count * 16 - 104) / 57;
            }
            dialog->scroll = dialog->scroll > dialog->count * 16 - 104 ? dialog->count * 16 - 104 :
                    dialog->scroll;
        }
    }
        break;
    }
    for (j = 0; j < dialog->options; j++) {
        if (Ov002_HitTestDialogButton(&dialog->buttons[j], x, y)) {
            if (dialog->cycleChoices == 0) {
                dialog->selection = j;
            } else if (j == dialog->selection && Ov002_IsDialogChoiceEnabled(dialog,
                    dialog->index) == 0) {
                continue;
            }
            if (Touch_IsHeld()) {
                dialog->buttons[j].highlight = 1;
                break;
            }
            if (Touch_IsReleased()) {
                Ov002_PressDialogButton(&dialog->buttons[j]);
            }
            break;
        }
    }
    if (oldIndex == dialog->index && oldSelection == dialog->selection) {
        return;
    }
    if (dialog->mode == PROMPT_OPTIONS) {
        Sound_PlayEffect(72, -1, 0, 3);
    } else {
        Sound_PlayEffect(56, -1, 0, 3);
    }
}

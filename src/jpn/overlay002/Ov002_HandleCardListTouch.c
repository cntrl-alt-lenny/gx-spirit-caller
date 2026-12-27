#include "game/ov002_list_view.h"

typedef struct { int x, y; } Pair;
extern void Touch_GetPoint(int *, int *);
extern unsigned int Touch_IsPressed(void);
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);
extern int Touch_IsPressedTwice(void);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Ov002_GetListSelectionLimit(void);
extern int Ov002_GetCardListCount(void);
extern int Ov002_HitTestDialogButton(Ov002DialogButton *button, int, int);
extern void Ov002_PressDialogButton(Ov002DialogButton *button);
extern int Ov002_IsDialogChoiceEnabled(Ov002Dialog *dialog, int index);
extern void Ov002_DrawDialogChoice(Ov002Dialog *dialog, int index);
extern int Ov002_GetDialogTop(Ov002Dialog *dialog);
extern Pair Ov002_GetDialogChoicePosition(Ov002Dialog *out, int dialog);
extern void Ov002_DrawListCardDetails(Ov002Dialog *list);
extern void Ov002_SortCardList(Ov002Dialog *list, int mode);
extern int Ov002_HandleSliderTouch(Ov002Slider *slider);

void Ov002_HandleCardListTouch(Ov002Dialog *dialog) {
    int x, y;
    int n, i, index;

    Touch_GetPoint(&x, &y);
    y -= Ov002_GetDialogTop(dialog);
    if (Ov002_HandleSliderTouch((Ov002Slider *)&dialog->unk1F8)) {
        index = dialog->bar.shown ? dialog->bar.top : 0;
        if (dialog->scroll != index) {
            dialog->scroll = index;
            Ov002_DrawListCardDetails(dialog);
        }
        return;
    }
    n = Ov002_GetCardListCount() > 6 ? 6 : Ov002_GetCardListCount();
    if (y >= 24 && y < 40 && x >= 36 && x < 228) {
        index = (x - 36) / 24;
        if (Touch_IsPressed()) {
            Ov002_SortCardList(dialog, index);
            dialog->cursor = 0;
            Sound_PlayEffect(0x3a, -1, 0, 1);
            return;
        }
    }
    Pair pos = Ov002_GetDialogChoicePosition(dialog, 0);
    if (y >= pos.y - 16 && y < pos.y + 16) {
        if (x < pos.x - 16) {
            if (dialog->scroll > 0) {
                if (--dialog->unk50 <= - 16) {
                    dialog->unk50 = -8;
                    Ov002_DrawDialogChoice(dialog, dialog->scroll - 1);
                    Sound_PlayEffect(0x38, -1, 0, 3);
                    dialog->cursor = 0;
                }
            }
            return;
        }
        if (x < Ov002_GetDialogChoicePosition(dialog, n - 1).x + 16) {
            if ((x - (pos.x - 20)) % 32 < 8) {
                dialog->invalid = 1;
            } else {
                index = dialog->scroll + (x - (pos.x - 16)) / 32;
                if (dialog->index != index) {
                    Ov002_DrawDialogChoice(dialog, index);
                    Sound_PlayEffect(0x38, -1, 0, 3);
                    dialog->cursor = 0;
                } else if (Touch_IsPressedTwice()) {
                    n = Ov002_GetListSelectionLimit();
                    if (n > 1 || dialog->mode == -72) {
                        if (dialog->buttons[1].active) {
                            Ov002_PressDialogButton(&dialog->buttons[1]);
                        } else if (dialog->buttons[2].active) {
                            Ov002_PressDialogButton(&dialog->buttons[2]);
                        }
                    } else if (n) {
                        Ov002_PressDialogButton(&dialog->buttons[0]);
                    }
                }
                dialog->index = index;
            }
            dialog->unk50 = 0;
            return;
        }
        if (dialog->scroll + DIALOG_VISIBLE_CARDS < Ov002_GetCardListCount()) {
            if (++dialog->unk50 >= 16) {
                dialog->unk50 = 8;
                Ov002_DrawDialogChoice(dialog, dialog->scroll + DIALOG_VISIBLE_CARDS);
                Sound_PlayEffect(0x38, -1, 0, 3);
                dialog->cursor = 0;
            }
        }
        return;
    }
    dialog->unk50 = 0;
    for (i = 0; i < dialog->options; i++) {
        if (Ov002_HitTestDialogButton((Ov002DialogButton *)&dialog->buttons[i], x, y)) {
            dialog->selection = i;
            dialog->cursor = 1;
            if (Ov002_IsDialogChoiceEnabled(dialog, dialog->index)) {
                if (Touch_IsHeld()) {
                    dialog->buttons[i].highlight = 1;
                    return;
                }
                if (Touch_IsReleased()) {
                    Ov002_PressDialogButton(&dialog->buttons[i]);
                }
                return;
            }
        }
    }
}

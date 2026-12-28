#include "../game/ov002_list_view.h"
#include "../game/scene2d.h"

typedef struct { int x, y; } Point;
extern int Touch_IsPressedTwice(void);
extern int Ov002_GetListSelectionLimit(void);
extern int Ov002_GetCardListCount(void);
extern int Ov002_HitTestDialogButton(Ov002DialogButton *button, int x, int y);
extern void Ov002_PressDialogButton(Ov002DialogButton *button);
extern int Ov002_IsDialogChoiceEnabled(Ov002Dialog *dialog, int index);
extern void Ov002_DrawDialogChoice(Ov002Dialog *dialog, int index);
extern int Ov002_GetDialogTop(Ov002Dialog *dialog);
/* Defined with the result as a first parameter, Point *out; the original's stack use here needs it
 * returned instead. */
extern Point Ov002_GetDialogChoicePosition(Ov002Dialog *dialog, int index);
extern void Ov002_DrawListCardDetails(Ov002Dialog *dialog);
extern void Ov002_SortCardList(Ov002Dialog *dialog, int mode);
extern int Ov002_HandleSliderTouch(Ov002Slider *slider);

/* In order: the slider, the row of sort icons, the cards, the buttons. unk50 counts the frames that
 * the stylus is held beside the cards, to scroll them; it is negative on the left. */
void Ov002_HandleCardListTouch(Ov002Dialog *dialog) {
    int x, y;
    int visibleCount, i, index;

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
    visibleCount = Ov002_GetCardListCount() > DIALOG_VISIBLE_CARDS ? DIALOG_VISIBLE_CARDS :
            Ov002_GetCardListCount();
    if (y >= 24 && y < 40 && x >= 36 && x < 36 + SORT_COUNT * 24) {
        index = (x - 36) / 24;
        if (Touch_IsPressed()) {
            Ov002_SortCardList(dialog, index);
            dialog->cursor = 0;
            PLAY_SOUND(SOUND_DECIDE);
            return;
        }
    }
    Point first = Ov002_GetDialogChoicePosition(dialog, 0);
    if (y >= first.y - 16 && y < first.y + 16) {
        if (x < first.x - 16) {
            if (dialog->scroll > 0) {
                if (--dialog->unk50 <= -16) {
                    dialog->unk50 = -8;
                    Ov002_DrawDialogChoice(dialog, dialog->scroll - 1);
                    Sound_PlayEffect(SOUND_CURSOR, -1, 0, 3);
                    dialog->cursor = 0;
                }
            }
            return;
        }
        if (x < Ov002_GetDialogChoicePosition(dialog, visibleCount - 1).x + 16) {
            if ((x - (first.x - 20)) % 32 < 8) {
                dialog->invalid = 1;
            } else {
                index = dialog->scroll + (x - (first.x - 16)) / 32;
                if (dialog->index != index) {
                    Ov002_DrawDialogChoice(dialog, index);
                    Sound_PlayEffect(SOUND_CURSOR, -1, 0, 3);
                    dialog->cursor = 0;
                } else if (Touch_IsPressedTwice()) {
                    int limit = Ov002_GetListSelectionLimit();
                    if (limit > 1 || dialog->mode == -0x48) {
                        if (dialog->buttons[1].active) {
                            Ov002_PressDialogButton(&dialog->buttons[1]);
                        } else if (dialog->buttons[2].active) {
                            Ov002_PressDialogButton(&dialog->buttons[2]);
                        }
                    } else if (limit) {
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
                Sound_PlayEffect(SOUND_CURSOR, -1, 0, 3);
                dialog->cursor = 0;
            }
        }
        return;
    }
    dialog->unk50 = 0;
    for (i = 0; i < dialog->options; i++) {
        if (Ov002_HitTestDialogButton(&dialog->buttons[i], x, y)) {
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

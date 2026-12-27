#include "game/ov002_dialog.h"
#include "../game/ov002_list.h"

#include <runtime/stdio.h>

extern char *DialogText_Get(int index);
extern int Ov002_GetListSelectionLimit(void);
extern int Ov002_GetCardListCount(void);
extern void Ov002_InitDialogButton(Ov002DialogButton *button, int x, int y, int label,
        int tiles, int value);
extern void Ov002_OpenDialog(Ov002Dialog *self, int mode, char *text, int bits);
extern void Ov002_BuildCardListIndices(Ov002Dialog *dialog);
extern void Ov002_DrawDialogFrame(void *dialog, int rows);
extern void Ov002_SortCardList(Ov002Dialog *list, int mode);
extern int Ov002_GetDialogTop(Ov002Dialog *dialog);
extern void Ov002_ToggleCardText(void *menu);

extern char data_ov002_022d19bc[];

void Ov002_OpenCardListDialog(Ov002Dialog *dialog, int kind) {
    char buf[0x100];
    char *text;
    char *format;

    if (kind < 5) {
        text = DialogText_Get(0x246 + (kind - 1) * 2 +
                (CARD_LIST.player == (DUEL_INFO.localPlayer ^ 1)));
    } else if (kind == 5) {
        text = DialogText_Get(0x24e);
    } else if (kind >= 8 && kind <= LIST_FIXED_ALL) {
        format = DialogText_Get(0x250);
        sprintf(buf, format, Ov002_GetListSelectionLimit());
        text = buf;
    } else if (kind >= 0x29 && kind <= LIST_ADJUSTED_ALL) {
        format = DialogText_Get(0x251);
        sprintf(buf, format, Ov002_GetListSelectionLimit());
        text = buf;
    } else if (kind == 0x48) {
        text = DialogText_Get(0x252);
    } else {
        text = DialogText_Get(0x24f);
    }
    Ov002_OpenDialog(dialog, -kind, text, 0);
    Ov002_BuildCardListIndices(dialog);
    dialog->scroll = 0;
    dialog->count = Ov002_GetCardListCount();
    dialog->cursor = 0;
    dialog->sort = 0;
    Ov002_DrawDialogFrame(dialog, dialog->sort);
    Ov002_SortCardList(dialog, 0);
    if (kind <= 5) {
        Ov002_InitDialogButton(&dialog->buttons[0], 14, 16, 1, 0xac40, 0);
        dialog->options = 1;
        dialog->selection = dialog->cancel = 0;
    } else if (Ov002_GetListSelectionLimit() > 1 || kind == 0x48) {
        Ov002_InitDialogButton(&dialog->buttons[1], 10, 16, 14, 0xa040, 0);
        Ov002_InitDialogButton(&dialog->buttons[2], 10, 16, 13, 0xac40, 0);
        Ov002_InitDialogButton(&dialog->buttons[0], 18, 16, 11, 0xb840, 0);
        dialog->buttons[2].active = 0;
        dialog->buttons[2].pressTicks = 0;
        dialog->options = 3;
        dialog->selection = 0;
    } else {
        Ov002_InitDialogButton(&dialog->buttons[0], 14, 16, 10, 0xac40, 0);
        dialog->options = 1;
        dialog->selection = 0;
    }
    if (Ov002_GetCardListCount() > DIALOG_VISIBLE_CARDS) {
        if (dialog->bar.shown != 1) {
            dialog->bar.shown = 1;
            dialog->bar.unkC = -1;
        }
        {
            int y = Ov002_GetDialogTop(dialog);
            dialog->sliderX = 32;
            dialog->sliderY = y + 0x69;
        }
        dialog->bar.unk18 = 22;
        dialog->bar.unk1C = 24;
        dialog->bar.unk20 = 24;
        dialog->bar.unk24 = 0x90;
        dialog->bar.pageSize = DIALOG_VISIBLE_CARDS;
        dialog->bar.horizontal = 1;
        {
            int count = Ov002_GetCardListCount();
            dialog->bar.min = 0;
            dialog->bar.max = count - DIALOG_VISIBLE_CARDS;
            dialog->bar.unkC = -1;
        }
    }
    Ov002_ToggleCardText(data_ov002_022d19bc);
}

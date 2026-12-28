#include "../game/ov002_list_view.h"
#include "../game/ov002_list.h"
#include "../game/ov002_view.h"

#include <runtime/stdio.h>

/* Lists below LIST_CHOOSE_ONE are only for looking at, and LIST_ANY_NUMBER lets the player pick as
 * many cards as they like. */
enum { LIST_LAST_VIEW = 5, LIST_ANY_NUMBER = LIST_ADJUSTED_ALL + 1 };

/* Texts of DialogText_Get. The views 1 to 4 have two each, the second for the other player. */
enum {
    TEXT_VIEWS = 0x246, TEXT_LAST_VIEW = 0x24e, TEXT_CHOOSE_ONE = 0x24f, TEXT_FIXED = 0x250,
    TEXT_ADJUSTED = 0x251, TEXT_ANY_NUMBER = 0x252
};

extern char *DialogText_Get(int index);
extern int Ov002_GetListSelectionLimit(void);
extern int Ov002_GetCardListCount(void);
extern void Ov002_InitDialogButton(Ov002DialogButton *button, int x, int y, int label,
        int tiles, int value);
/* text is a text number or the address of a text. */
extern void Ov002_OpenDialog(Ov002Dialog *self, int mode, u32 text, u32 bits);
extern void Ov002_BuildCardListIndices(Ov002Dialog *dialog);
extern void Ov002_DrawDialogFrame(Ov002Dialog *dialog, int rows);
extern void Ov002_SortCardList(Ov002Dialog *dialog, int mode);
extern int Ov002_GetDialogTop(Ov002Dialog *dialog);
extern void Ov002_ToggleCardText(Ov002ActionMenu *menu);

/* Opens the dialog for the current card list. Its buttons are one to close a view, one to confirm a
 * single card, or three for several cards. More cards than fit get a slider. */
void Ov002_OpenCardListDialog(Ov002Dialog *dialog, int kind) {
    char buffer[0x100];
    char *text;
    char *format;

    if (kind < LIST_LAST_VIEW) {
        text = DialogText_Get(TEXT_VIEWS + (kind - 1) * 2 +
                (CARD_LIST.player == (DUEL_INFO.localPlayer ^ 1)));
    } else if (kind == LIST_LAST_VIEW) {
        text = DialogText_Get(TEXT_LAST_VIEW);
    } else if (kind >= LIST_CHOOSE_TWO && kind <= LIST_FIXED_ALL) {
        format = DialogText_Get(TEXT_FIXED);
        sprintf(buffer, format, Ov002_GetListSelectionLimit());
        text = buffer;
    } else if (kind >= LIST_ADJUSTED_BASE + 2 && kind <= LIST_ADJUSTED_ALL) {
        format = DialogText_Get(TEXT_ADJUSTED);
        sprintf(buffer, format, Ov002_GetListSelectionLimit());
        text = buffer;
    } else if (kind == LIST_ANY_NUMBER) {
        text = DialogText_Get(TEXT_ANY_NUMBER);
    } else {
        text = DialogText_Get(TEXT_CHOOSE_ONE);
    }
    Ov002_OpenDialog(dialog, -kind, (u32)text, 0);
    Ov002_BuildCardListIndices(dialog);
    dialog->scroll = 0;
    dialog->count = Ov002_GetCardListCount();
    dialog->cursor = 0;
    dialog->sort = SORT_LIST_ORDER;
    Ov002_DrawDialogFrame(dialog, dialog->sort);
    Ov002_SortCardList(dialog, SORT_LIST_ORDER);
    if (kind <= LIST_LAST_VIEW) {
        Ov002_InitDialogButton(&dialog->buttons[0], 14, 16, 1, 0xac40, 0);
        dialog->options = 1;
        dialog->selection = dialog->cancel = 0;
    } else if (Ov002_GetListSelectionLimit() > 1 || kind == LIST_ANY_NUMBER) {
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
        if (dialog->list.slider.shown != 1) {
            dialog->list.slider.shown = 1;
            dialog->list.slider.grabOffset = -1;
        }
        {
            int y = Ov002_GetDialogTop(dialog);

            dialog->sliderX = 32;
            dialog->sliderY = y + 105;
        }
        /* Width, border, size of the thumb and length of the track, as in Ov002Slider. */
        dialog->list.slider.width = 22;
        dialog->list.slider.border = 24;
        dialog->list.slider.thumbSize = 24;
        dialog->list.slider.trackLength = 144;
        dialog->list.slider.pageSize = DIALOG_VISIBLE_CARDS;
        dialog->list.slider.horizontal = 1;
        {
            int count = Ov002_GetCardListCount();

            dialog->list.slider.min = 0;
            dialog->list.slider.max = count - DIALOG_VISIBLE_CARDS;
            dialog->list.slider.grabOffset = -1;
        }
    }
    Ov002_ToggleCardText(&gOv002_ActionMenu);
}

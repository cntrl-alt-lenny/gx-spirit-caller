#include "../game/ov002_dialog.h"
#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

extern int Ov002_GetDisplayedListCardId(Ov002Dialog *dialog, int index);

void Ov002_ConfirmDialogChoice(Ov002Dialog *dialog) {
    int listKind;
    int entry;

    switch (dialog->mode) {
    case PROMPT_TYPE:
        TURN.dialogResult = dialog->index + 1;
        Ov002_RequestDialogClose(dialog);
        break;
    case PROMPT_ATTRIBUTE:
    case PROMPT_DIE:
        dialog->mask |= 1 << (dialog->index + 1);
        dialog->total++;
        if (dialog->total >= (unsigned short)dialog->bits) {
            TURN.dialogResult = dialog->mask;
            Ov002_RequestDialogClose(dialog);
        }
        break;
    default:
        TURN.dialogResult = dialog->index;
        Ov002_RequestDialogClose(dialog);
        break;
    }
    if (dialog->mode >= 0) {
        return;
    }
    listKind = -dialog->mode;
    if (listKind <= 5) {
        Ov002_RequestDialogClose(dialog);
        return;
    }
    if (listKind >= LIST_DECLARE) {
        TURN.dialogResult = Ov002_GetDisplayedListCardId(dialog, dialog->index);
        Ov002_RequestDialogClose(dialog);
        return;
    }
    if (listKind >= 0x48) {
        TURN.dialogResult = dialog->total;
        Ov002_RequestDialogClose(dialog);
        return;
    }
    if (listKind > 6 && listKind < 0x49) {
        if (Ov002_GetListSelectionLimit() == 1) {
            int index = dialog->list.entries[dialog->index].word;
            dialog->total++;
            Ov002_SetListSelectionOrder(index, dialog->total);
        }
        TURN.dialogResult = dialog->total;
        Ov002_RequestDialogClose(dialog);
        return;
    }
    if (listKind >= 6) {
        entry = dialog->list.entries[dialog->index].word;
        TURN.dialogResult = 1;
        Ov002_SetChosenListIndex(entry);
        Ov002_SetListSelectionOrder(entry, ++dialog->total);
        Ov002_RequestDialogClose(dialog);
    }
}

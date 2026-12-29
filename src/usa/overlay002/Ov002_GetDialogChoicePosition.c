#include "game/ov002_position.h"
#include "../game/ov002_dialog.h"
#include "../game/ov002_list_actions.h"

void Ov002_GetDialogChoicePosition(Ov002Point *out, Ov002Dialog *dialog, int index) {
    Ov002Point point;

    switch (dialog->mode) {
    case PROMPT_TYPE:
        point.x = ((index % 10) << 4) + 56;
        point.y = (dialog->row << 3) + ((index / 10) << 4) + 8;
        break;
    case PROMPT_ATTRIBUTE:
    case PROMPT_DIE:
    default:
        if (dialog->mode < 0) {
            point.x = 144 - ((Ov002_GetCardListCount() > DIALOG_VISIBLE_CARDS ?
                    DIALOG_VISIBLE_CARDS : Ov002_GetCardListCount()) * 32) / 2 + index * 32;
            point.y = 74;
        } else {
            point.x = index * 24 + 64;
            point.y = dialog->row * 8 + 8;
        }
        break;
    }
    *out = point;
}

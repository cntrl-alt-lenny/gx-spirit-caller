#include "../game/ov002_dialog.h"
#include "../game/ov002_list.h"

extern int Ov002_GetVisibleListCardId(int index);

int Ov002_GetDisplayedListCardId(Ov002Dialog *dialog, int index) {
    int listKind = -dialog->mode;

    switch (listKind) {
    case LIST_DECLARE:
    case DIALOG_DECLARE_NON_FUSION:
    case DIALOG_DECLARE_MONSTER:
        return dialog->cardIds[index];
    }
    return Ov002_GetVisibleListCardId(dialog->entries[index]);
}

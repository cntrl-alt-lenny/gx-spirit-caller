#include "../game/ov002_dialog.h"
#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

int Ov002_GetDisplayedListCardId(Ov002Dialog *dialog, int index) {
    int listKind = -dialog->mode;

    switch (listKind) {
    case LIST_DECLARE:
    case DIALOG_DECLARE_NON_FUSION:
    case DIALOG_DECLARE_MONSTER:
        return dialog->list.cardIds[index].word;
    }
    return Ov002_GetVisibleListCardId(dialog->list.entries[index].word);
}

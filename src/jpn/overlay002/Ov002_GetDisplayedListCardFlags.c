#include "../game/ov002_dialog.h"
#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

int Ov002_GetDisplayedListCardFlags(Ov002Dialog *dialog, int index) {
    int listKind = -dialog->mode;

    switch (listKind) {
    case LIST_DECLARE:
    case DIALOG_DECLARE_NON_FUSION:
    case DIALOG_DECLARE_MONSTER:
        return 0;
    }
    return Ov002_GetListCardDisplayFlags(dialog->list.entries[index].word);
}

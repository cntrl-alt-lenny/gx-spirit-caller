#include "../game/ov002_dialog.h"
#include "../game/ov002_list.h"

extern unsigned int Ov002_GetListCardArea(int index);

int Ov002_GetDisplayedListCardArea(Ov002Dialog *dialog, int index) {
    int listKind = -dialog->mode;

    switch (listKind) {
    case LIST_DECLARE:
    case DIALOG_DECLARE_NON_FUSION:
    case DIALOG_DECLARE_MONSTER:
        return 0;
    }
    return Ov002_GetListCardArea(dialog->entries[index]);
}

#include "../game/ov002_dialog.h"
#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

int Ov002_GetDisplayedListSelectionOrder(Ov002Dialog *dialog, int index) {
    return Ov002_GetListSelectionOrder(dialog->list.entries[index].word);
}

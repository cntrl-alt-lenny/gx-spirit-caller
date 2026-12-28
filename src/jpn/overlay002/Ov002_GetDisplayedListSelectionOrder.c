#include "../game/ov002_dialog.h"
#include "../game/ov002_list.h"

extern int Ov002_GetListSelectionOrder(int index);

int Ov002_GetDisplayedListSelectionOrder(Ov002Dialog *dialog, int index) {
    return Ov002_GetListSelectionOrder(dialog->entries[index]);
}

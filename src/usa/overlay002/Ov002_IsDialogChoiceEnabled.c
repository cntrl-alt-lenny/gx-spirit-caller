#include "../game/ov002_dialog.h"
#include "../game/ov002_list.h"

extern int Ov002_GetListSelectionLimit(void);
extern Ov002CardWord *Ov002_GetListCard(int index);
extern int Ov002_GetDisplayedListSelectionOrder(Ov002Dialog *dialog, int index);

int Ov002_IsDialogChoiceEnabled(Ov002Dialog *dialog, int index) {
    int limit;
    int mode;

    switch (dialog->mode) {
    case PROMPT_OPTIONS:
        return Ov002_GetListCard(index)->marked;
    case PROMPT_TYPE:
        return (dialog->bits >> (index + 1)) & 1;
    case PROMPT_ATTRIBUTE:
    case PROMPT_DIE:
        if (((u32)dialog->mask >> (index + 1)) & 1) {
            return 0;
        }
        return ((unsigned short)(dialog->bits >> 16) >> (index + 1)) & 1;
    }
    if (dialog->mode < 0) {
        limit = Ov002_GetListSelectionLimit();
        if (limit > 1) {
            switch (dialog->selection) {
            case 0:
                mode = -dialog->mode;
                if (mode < LIST_ADJUSTED_BASE) {
                    return dialog->total == limit;
                }
                if (dialog->total > 0 || mode == 0x48) {
                    return 1;
                }
                return 0;
            case 1:
                if (Ov002_GetDisplayedListSelectionOrder(dialog, dialog->index) == 0) {
                    if (dialog->total < Ov002_GetListSelectionLimit()) {
                        return 1;
                    }
                }
                return 0;
            case 2:
                return Ov002_GetDisplayedListSelectionOrder(dialog, dialog->index) > 0;
            }
        }
    }
    return 1;
}

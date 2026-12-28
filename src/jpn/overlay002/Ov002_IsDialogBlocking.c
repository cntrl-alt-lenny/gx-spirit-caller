#include "../game/ov002_dialog.h"

int Ov002_IsDialogBlocking(Ov002Dialog *dialog) {
    switch (dialog->mode) {
    case PROMPT_HAND:
    case PROMPT_REMAINING_LEVEL:
        return 0;
    }
    return dialog->active;
}

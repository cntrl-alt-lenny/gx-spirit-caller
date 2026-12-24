#include "../game/ov006_core.h"

int Ov006_CloseDialog(Dialog *dialog) {
    if (dialog->script != 0) {
        Script_Close(dialog->script);
        dialog->script = 0;
    }
    Ov006_ShowDialogWindow(dialog, 0);
    Ov006_ShowDialogText(dialog, 0);
    return 1;
}

#include "../game/ov006_core.h"

int Ov006_ClosePopup(Popup *popup) {
    if (popup->script != 0) {
        Script_Close(popup->script);
        popup->script = 0;
    }
    Ov006_ShowPopupWindow(popup, 0);
    Ov006_ShowPopupText(popup, 0);
    if (popup->windowMap != 0) {
        Task_InvokeLocked(popup->windowMap);
        popup->windowMap = 0;
    }
    return 1;
}

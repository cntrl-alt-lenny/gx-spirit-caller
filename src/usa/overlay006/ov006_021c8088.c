#include "../game/ov006_core.h"

int Ov006_SetPopupList(Popup *popup, int list, int copies) {
    popup->list = list;
    popup->copies = copies;
    return 1;
}

#include "../game/ov006_core.h"

int Ov006_InitPopup(Popup *popup) {
    Fill32(0, &data_ov006_0225de1c, sizeof(Popup));
    return 1;
}

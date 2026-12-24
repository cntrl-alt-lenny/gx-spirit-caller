#include "../game/ov006_core.h"

int Ov006_InitDialog(Dialog *dialog) {
    Fill32(0, &gOv006_Dialog, sizeof(Dialog));
    return 1;
}

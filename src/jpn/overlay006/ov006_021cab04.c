#include "../game/ov006_core.h"

int Ov006_InitDrag(Drag *drag) {
    Fill32(0, &gOv006_Drag, sizeof(Drag));
    return 1;
}

#include "../game/ov006_core.h"

int Ov006_StopDrag(Drag *drag) {
    drag->active = 0;
    Ov006_ShowDrag(drag, 0);
    return 1;
}

#include "../game/ov006_core.h"

int Ov006_SetDragSource(Drag *drag, int list, int pictures) {
    drag->list = list;
    drag->pictures = pictures;
    return 1;
}

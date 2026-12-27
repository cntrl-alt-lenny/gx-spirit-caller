#include "../game/ov002_list.h"

int Ov002_GetListSelectionOrder(int index) {
    return (int)LIST_AREAS[index] >> 8;
}

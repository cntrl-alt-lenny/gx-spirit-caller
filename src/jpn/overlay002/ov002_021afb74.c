#include "../game/ov002_list.h"

unsigned int Ov002_GetListCardArea(int index) {
    return LIST_AREAS[index] & 0xff;
}

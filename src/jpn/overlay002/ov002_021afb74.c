#include "../game/ov002_list.h"
#include "../game/ov002_list_actions.h"

unsigned int Ov002_GetListCardArea(int index) {
    return LIST_AREAS[index] & 0xff;
}

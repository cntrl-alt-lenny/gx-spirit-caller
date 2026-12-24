#include "ov002_core.h"
extern char data_ov002_022cf180[];
extern unsigned int Card_GetType(int id);

int Ov002_CountInGraveByType(int player, int arg1) {
    int off = (player & 1) * 0x868;
    unsigned int precheck = *(unsigned int *)(data_ov002_022cf180 + off);
    unsigned int i;
    unsigned int count = 0;
    for (i = 0; i < precheck; i++, precheck = *(unsigned int *)(data_ov002_022cf16c + off + 0x14)) {
        struct Ov002Slot *arr = (struct Ov002Slot *)(data_ov002_022cf16c + off + 0x418);
        if (arg1 == (int)Card_GetType(arr[i].id))
            count++;
    }
    return count;
}

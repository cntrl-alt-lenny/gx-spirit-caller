#include "ov002_core.h"
extern char data_ov002_022cf180[];
extern int Card_GetType(int id);
extern int Card_GetIcon(int id);

int func_ov002_021bd4ec(int player, int val) {
    int off = (player & 1) * 0x868;
    unsigned int precheck = *(unsigned int *)(data_ov002_022cf180 + off);
    unsigned int i;
    int matchcount = 0;
    for (i = 0; i < precheck; i++, precheck = *(unsigned int *)(data_ov002_022cf16c + off + 0x14)) {
        struct Ov002Slot *arr = (struct Ov002Slot *)(data_ov002_022cf16c + off + 0x418);
        int id = arr[i].id;
        if (Card_GetType(id) == 0x17) {
            if (Card_GetIcon(id) == val)
                matchcount++;
        }
    }
    return matchcount;
}

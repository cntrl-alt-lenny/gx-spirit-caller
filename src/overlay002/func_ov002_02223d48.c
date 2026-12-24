/* func_ov002_02223d48: unless cd3f4.unk14 is set, run Ov002_DestroySlot(arg0, cd3f4.unk4,
 * cd3f4.unk20). */
#include "ov002_core.h"
extern int Ov002_DestroySlot(void *arg0, int a, int b);

int func_ov002_02223d48(void *arg0) {
    if (*(int *)(gOv002_Battle + 0x14) != 0)
        return 0;
    Ov002_DestroySlot(arg0, *(int *)(gOv002_Battle + 4),
                        *(int *)(gOv002_Battle + 0x20));
    return 0;
}

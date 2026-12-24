#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int func_ov002_021b3f74(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern int Ov002_GetSlotCardId(int a0, int a1);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int func_ov002_022673e8(int a) {
    unsigned int i;
    i = data_ov002_022cf08c.scanIndex;
    while (i <= 4) {
        if (Ov002_IsCardActiveAt(a, i, 0x13b2) != 0 &&
            func_ov002_021b3f74(a, i, 0x13b2, 2) != 0) {
            Ov002Slot *e = &data_ov002_022cf08c.players[a & 1].slots[i];
            Ov002_QueueCardActivation(a, i, e->card.index * 2 + e->card.player);
            Ov002_QueueAddSlotEffect(a, i, (unsigned short)Ov002_GetSlotCardId(a, i), 3, 1);
            ++data_ov002_022cf08c.scanIndex;
            return 0;
        }
        i = ++data_ov002_022cf08c.scanIndex;
    }
    return 1;
}

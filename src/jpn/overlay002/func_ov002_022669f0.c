#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern int Ov002_CountMonsters(int arg0);
extern void Ov002_QueueCardActivation(int arg0, int arg1, int idx);
extern int Ov002_QueueChangePosition(int a, int b, int c, int d, int e, int f);
extern void Ov002_QueueSetSlotFlag(int arg0, int arg1, int arg2, int arg3);

int func_ov002_022669f0(int a) {
    unsigned int i;
    for (i = data_ov002_022cf08c.scanIndex; i <= 4; i = ++data_ov002_022cf08c.scanIndex) {
        if (Ov002_IsCardActiveAt(a, i, 0x1338) && Ov002_CountMonsters(a) == 1) {
            Ov002Slot *p = &data_ov002_022cf08c.players[a & 1].slots[i];
            Ov002_QueueCardActivation(a, i, p->card.index * 2 + p->card.player);
            if (data_ov002_022cf08c.players[a & 1].slots[i].value == 0)
                Ov002_QueueChangePosition(a, i, 0, 0, 0x1338, 0);
            Ov002_QueueSetSlotFlag(a, i, 0x15, 1);
            data_ov002_022cf08c.scanIndex++;
            return 0;
        }
    }
    return 1;
}

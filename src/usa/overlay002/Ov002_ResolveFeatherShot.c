#include "../game/ov002_duel.h"

extern int Ov002_IsTargetStillThere(void *self, int a, int *out);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int Ov002_CountMonsters(int arg0);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int Ov002_SlotHasEffect(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotEffectValue(int arg0, int arg1, int arg2);
extern void Ov002_QueueRemoveSlotEffect(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);

int Ov002_ResolveFeatherShot(unsigned short *self) {
    int out;
    if (Ov002_IsTargetStillThere(self, 0, &out)) {
        int p = out & 0xff;
        int i = ((unsigned short)out >> 8) & 0xff;
        if (func_ov002_02257564((int)self, p, i)) {
            Ov002Slot *slot = data_ov002_022cf08c.players[p & 1].slots;
            int v = slot[i].card.index * 2 + slot[i].card.player;
            Ov002_QueueAddSlotEffect(p, i, *self, 2, (unsigned short)Ov002_CountMonsters(p));
            if (Ov002_SlotHasEffect(p, 11, 0x195b)) {
                if (v != Ov002_GetSlotEffectValue(p, 11, 0x195b)) {
                    Ov002_QueueRemoveSlotEffect(p, 11, *self, 1);
                    Ov002_AddPlayerEffect(p, *self, 1, 0);
                }
            } else {
                Ov002_AddPlayerEffect(p, *self, 1, (unsigned short)v);
            }
        }
    }
    return 0;
}

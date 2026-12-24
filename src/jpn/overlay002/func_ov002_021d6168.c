#include "../game/ov002_duel.h"

extern void Ov002_QueueRemoveSlotEffectByPair(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
extern int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, unsigned short v);
void func_ov002_021d6168(int player, int slot) {
    unsigned short value = data_ov002_022cf08c.players[player & 1].slots[slot].chain;
    if (value == 0) return;
    do {
        Ov002Node *node = &data_ov002_022cf08c.nodes[value];
        value = node->next;
        switch (node->kind) {
        case 6: {
            int lo = node->pair & 0xff;
            int hi = (node->pair >> 8) & 0xff;
            if (data_ov002_022cf08c.players[lo & 1].slots[hi].card.id == 0x19ed)
                Ov002_SendSlotToGraveByCardId(lo, hi, 0, 0);
            break;
        }
        case 10: case 11: case 12: case 13: {
            int packed = node->pair;
            Ov002_QueueRemoveSlotEffectByPair(player, slot, packed, 0);
            Ov002_DestroySlotByCardId(packed & 0xff, (packed >> 8) & 0xff, 0, 0);
            break;
        }
        }
    } while (value != 0);
}

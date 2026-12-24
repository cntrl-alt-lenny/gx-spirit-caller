#include "../game/ov002_duel.h"

extern int Card_HasSameName(int a, int b);
extern void Ov002_QueueShowCardEffect(int arg0, int arg1);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
extern void Ov002_QueueUpdateEffectNodeToClear(int arg0, int arg1, int unused2, int unused3);
void func_ov002_02256e50(int card)
{
    int i, side;
    unsigned int index;
    Ov002Node *entry;
    for (i = 0; i < 2; i++) {
        side = data_ov002_022cf08c.turnPlayer ^ i;
        index = data_ov002_022cf08c.players[side & 1].slots[11].chain;
        while (index != 0) {
            entry = &data_ov002_022cf08c.nodes[index];
            index = entry->next;
            if (entry->kind == 1 && entry->pair == 0x1a9d && Card_HasSameName(entry->value, card) != 0) {
                Ov002_QueueShowCardEffect(side, 0x1a9d);
                Ov002_QueueLoseLifePointsByEffect(side, 1000, 0, 0x1a9d);
                Ov002_QueueUpdateEffectNodeToClear(side, 11, 0x1a9d, entry->value);
            }
        }
    }
}

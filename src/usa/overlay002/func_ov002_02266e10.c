#include "../game/ov002_duel.h"

extern int Ov002_IsCardActiveAt(int player, int idx, int arg);
extern int Ov002_CountRemovedMonstersExceptValue80(int player);
extern void Ov002_QueueCardActivation(int player, int idx, int val);
extern int Ov002_QueueLoseLifePointsByEffect(int player, int val, int a, int b);

int func_ov002_02266e10(int player)
{
    unsigned int i;
    int other;

    if (data_ov002_022cf08c.scanIndex == 0) {
        data_ov002_022cf08c.scanIndex = 5;
    }

    i = data_ov002_022cf08c.scanIndex;
    if (i < 10) {
        other = 1 - player;
        do {
            if (Ov002_IsCardActiveAt(player, i, 0x1491) != 0) {
                int n = Ov002_CountRemovedMonstersExceptValue80(other);
                if (n != 0) {
                    Ov002CardWord *s = &data_ov002_022cf08c.players[player & 1].slots[i].card;
                    Ov002_QueueCardActivation(player, i, s->index * 2 + s->player);
                    Ov002_QueueLoseLifePointsByEffect(other, n * 100, 1, 0x1491);
                    i = data_ov002_022cf08c.scanIndex;
                    data_ov002_022cf08c.scanIndex = i + 1;
                    return 0;
                }
            }
            i = data_ov002_022cf08c.scanIndex + 1;
            data_ov002_022cf08c.scanIndex = i;
        } while (i < 10);
    }
    return 1;
}

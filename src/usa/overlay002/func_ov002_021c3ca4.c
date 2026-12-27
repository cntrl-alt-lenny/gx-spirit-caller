#include "../game/ov002_duel.h"

extern int Ov002_IsHandOpen(int a0);
extern unsigned int Ov002_Random(unsigned int upperBound);
extern void Ov002_CopyCardWord(int *dst, const int *src);

int func_ov002_021c3ca4(int player)
{
    int temp;
    int i;
    Ov002CardWord *last;
    Ov002CardWord *pick;
    int off;
    int index;
    if (Ov002_IsHandOpen(player) != 0)
        return 0;
    i = data_ov002_022cf08c.players[player & 1].handCount;
    if (i == 0)
        return 0;
    i--;
    if (i > 0) {
        last = &data_ov002_022cf08c.players[player & 1].hand[i];
        do {
            pick = &data_ov002_022cf08c.players[player & 1].hand[Ov002_Random(i + 1)];
            Ov002_CopyCardWord(&temp, (int *)pick);
            Ov002_CopyCardWord((int *)pick, (int *)last);
            Ov002_CopyCardWord((int *)last, &temp);
            i--;
            last--;
        } while (i > 0);
    }
    return 1;
}

#include "../game/ov002_duel.h"

extern int Ov002_CardWordsEqual(int *a, int *b);
extern int func_ov002_021c2fdc(u32 a, u32 i);

int func_ov002_021c3070(int player, int *card)
{
    u32 i = 0;

    if (i < data_ov002_022cf08c.players[player & 1].removedCount) {
        Ov002CardWord *c;
        c = data_ov002_022cf08c.players[player & 1].removed;
        do {
            if (Ov002_CardWordsEqual((int *)c, card))
                return func_ov002_021c2fdc(player, i);
            i++;
            c++;
        } while (i < data_ov002_022cf08c.players[player & 1].removedCount);
    }
    return 0;
}

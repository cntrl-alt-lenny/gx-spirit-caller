#include "../game/ov002_duel.h"

extern void Ov002_CopyCardWord(int *dst, const int *src);
extern int Ov002_CardWordsEqual(int *a, int *b);
int func_ov002_021ba444(int player, int *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < data_ov002_022cf08c.players[player].extraCount) {
        do {
            if (Ov002_CardWordsEqual((int *)&data_ov002_022cf08c.players[player].extra[index], value)) {
                --data_ov002_022cf08c.players[player].extraCount;
                if (index < data_ov002_022cf08c.players[player].extraCount) {
                    do {
                        Ov002_CopyCardWord((int *)&data_ov002_022cf08c.players[player].extra[index], (int *)&data_ov002_022cf08c.players[player].extra[index + 1]);
                        ++index;
                    } while (index < data_ov002_022cf08c.players[player].extraCount);
                }
                return 1;
            }
            ++index;
        } while (index < data_ov002_022cf08c.players[player].extraCount);
    }
    return 0;
}

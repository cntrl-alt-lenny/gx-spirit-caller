#include "../game/ov002_duel.h"

extern void Ov002_CopyCardWord(int *dst, const int *src);
extern int Ov002_CardWordsEqual(int *a, int *b);
extern void Ov002_ClearDuelBytes(void *dst, int size);
int func_ov002_021c3714(int player, int *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < data_ov002_022cf08c.players[player].handCount) {
        do {
            if (Ov002_CardWordsEqual((int *)&data_ov002_022cf08c.players[player].hand[index], value)) {
                --data_ov002_022cf08c.players[player].handCount;
                if (index < data_ov002_022cf08c.players[player].handCount) {
                    do {
                        Ov002_CopyCardWord((int *)&data_ov002_022cf08c.players[player].hand[index], (int *)&data_ov002_022cf08c.players[player].hand[index + 1]);
                        ++index;
                    } while (index < data_ov002_022cf08c.players[player].handCount);
                }
                Ov002_ClearDuelBytes(&data_ov002_022cf08c.players[player].hand[data_ov002_022cf08c.players[player].handCount], 4);
                return 1;
            }
            ++index;
        } while (index < data_ov002_022cf08c.players[player].handCount);
    }
    return 0;
}

#include "../game/ov002_duel.h"

extern void Ov002_CopyCardWord(int *dst, const int *src);
extern int Ov002_CardWordsEqual(int *a, int *b);
int Ov002_RemoveDeckCardByWord(int player, int *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < data_ov002_022cf08c.players[player].deckCount) {

        do {
            if (Ov002_CardWordsEqual((int *)&data_ov002_022cf08c.players[player].deck[index], value)) {
                --data_ov002_022cf08c.players[player].deckCount;
                if (index < data_ov002_022cf08c.players[player].deckCount) {
                    do {
                        Ov002_CopyCardWord((int *)&data_ov002_022cf08c.players[player].deck[index], (int *)&data_ov002_022cf08c.players[player].deck[index + 1]);
                        ++index;
                    } while (index < data_ov002_022cf08c.players[player].deckCount);
                }
                return 1;
            }
            ++index;
        } while (index < data_ov002_022cf08c.players[player].deckCount);
    }
    return 0;
}

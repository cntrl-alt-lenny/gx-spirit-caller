#include "../game/ov002_duel.h"

extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern int Ov002_CardWordsEqual(Ov002CardWord *a, Ov002CardWord *b);
int Ov002_RemoveDeckCardByWord(int player, Ov002CardWord *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < gOv002_Duel.players[player].deckCount) {

        do {
            if (Ov002_CardWordsEqual(&gOv002_Duel.players[player].deck[index], value)) {
                --gOv002_Duel.players[player].deckCount;
                if (index < gOv002_Duel.players[player].deckCount) {
                    do {
                        Ov002_CopyCardWord(&gOv002_Duel.players[player].deck[index],
                                &gOv002_Duel.players[player].deck[index + 1]);
                        ++index;
                    } while (index < gOv002_Duel.players[player].deckCount);
                }
                return 1;
            }
            ++index;
        } while (index < gOv002_Duel.players[player].deckCount);
    }
    return 0;
}

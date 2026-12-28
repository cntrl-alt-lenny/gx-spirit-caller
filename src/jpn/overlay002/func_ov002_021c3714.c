#include "../game/ov002_duel.h"

extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern int Ov002_CardWordsEqual(Ov002CardWord *a, Ov002CardWord *b);
extern void Ov002_ClearDuelBytes(void *dst, int size);
int Ov002_RemoveFromHand(int player, Ov002CardWord *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < gOv002_Duel.players[player].handCount) {
        do {
            if (Ov002_CardWordsEqual(&gOv002_Duel.players[player].hand[index], value)) {
                --gOv002_Duel.players[player].handCount;
                if (index < gOv002_Duel.players[player].handCount) {
                    do {
                        Ov002_CopyCardWord(&gOv002_Duel.players[player].hand[index],
                                &gOv002_Duel.players[player].hand[index + 1]);
                        ++index;
                    } while (index < gOv002_Duel.players[player].handCount);
                }
                Ov002_ClearDuelBytes(&gOv002_Duel.players[player].hand[gOv002_Duel.players[player].handCount], 4);
                return 1;
            }
            ++index;
        } while (index < gOv002_Duel.players[player].handCount);
    }
    return 0;
}

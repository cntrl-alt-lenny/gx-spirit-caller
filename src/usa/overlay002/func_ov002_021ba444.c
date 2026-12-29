#include "../game/ov002_duel.h"

int Ov002_RemoveExtraDeckCardByWord(int player, Ov002CardWord *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < gOv002_Duel.players[player].extraCount) {
        do {
            if (Ov002_CardWordsEqual(&gOv002_Duel.players[player].extra[index], value)) {
                --gOv002_Duel.players[player].extraCount;
                if (index < gOv002_Duel.players[player].extraCount) {
                    do {
                        Ov002_CopyCardWord(&gOv002_Duel.players[player].extra[index],
                                &gOv002_Duel.players[player].extra[index + 1]);
                        ++index;
                    } while (index < gOv002_Duel.players[player].extraCount);
                }
                return 1;
            }
            ++index;
        } while (index < gOv002_Duel.players[player].extraCount);
    }
    return 0;
}

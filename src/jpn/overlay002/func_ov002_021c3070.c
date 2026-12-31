#include "../game/ov002_duel.h"
#include "../game/ov002_piles.h"

int Ov002_RemoveRemovedCardByWord(int player, Ov002CardWord *card)
{
    u32 i = 0;

    if (i < gOv002_Duel.players[player & 1].removedCount) {
        Ov002CardWord *c;
        c = gOv002_Duel.players[player & 1].removed;
        do {
            if (Ov002_CardWordsEqual(c, card)) {
                return Ov002_DeleteRemovedCardAt(player, i);
            }
            i++;
            c++;
        } while (i < gOv002_Duel.players[player & 1].removedCount);
    }
    return 0;
}

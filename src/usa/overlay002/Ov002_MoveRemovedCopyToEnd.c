/* Ov002_MoveRemovedCopyToEnd: move one of a player's removed cards to the end of the list. */
#include "../game/ov002_duel.h"

extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
void Ov002_MoveRemovedCopyToEnd(int player, u16 copy)
{
    int i;
    for (i = gOv002_Duel.players[player & 1].removedCount - 1; i >= 0; i--) {
        Ov002CardWord *card = &gOv002_Duel.players[player & 1].removed[i];
        if (copy == card->index * 2 + card->player) {
            Ov002_CopyCardWord(&gOv002_Duel.players[player & 1].removed[gOv002_Duel.players[player & 1].removedCount], &gOv002_Duel.players[player & 1].removed[i]);
            gOv002_Duel.players[player & 1].removedValues[gOv002_Duel.players[player & 1].removedCount] = gOv002_Duel.players[player & 1].removedValues[i];
            while (i < gOv002_Duel.players[player & 1].removedCount) {
                Ov002_CopyCardWord(&gOv002_Duel.players[player & 1].removed[i], &gOv002_Duel.players[player & 1].removed[i + 1]);
                gOv002_Duel.players[player & 1].removedValues[i] = gOv002_Duel.players[player & 1].removedValues[i + 1];
                i++;
            }
            return;
        }
    }
}

/* Ov002_MoveRemovedCopyToEnd: move one of a player's removed cards to the end of the list. */
#include "../game/ov002_duel.h"

extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
void Ov002_MoveRemovedCopyToEnd(int player, u16 id)
{
    int i;
    for (i = data_ov002_022cf08c.players[player & 1].removedCount - 1; i >= 0; i--) {
        Ov002CardWord *card = &data_ov002_022cf08c.players[player & 1].removed[i];
        if (id == card->index * 2 + card->player) {
            Ov002_CopyCardWord(&data_ov002_022cf08c.players[player & 1].removed[data_ov002_022cf08c.players[player & 1].removedCount], &data_ov002_022cf08c.players[player & 1].removed[i]);
            data_ov002_022cf08c.players[player & 1].removedValues[data_ov002_022cf08c.players[player & 1].removedCount] = data_ov002_022cf08c.players[player & 1].removedValues[i];
            while (i < data_ov002_022cf08c.players[player & 1].removedCount) {
                Ov002_CopyCardWord(&data_ov002_022cf08c.players[player & 1].removed[i], &data_ov002_022cf08c.players[player & 1].removed[i + 1]);
                data_ov002_022cf08c.players[player & 1].removedValues[i] = data_ov002_022cf08c.players[player & 1].removedValues[i + 1];
                i++;
            }
            return;
        }
    }
}

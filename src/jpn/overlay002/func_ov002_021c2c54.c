/* func_ov002_021c2c54: move one of a player's removed cards to the end of the list. */
#include "../game/ov002_duel.h"

extern void func_ov002_021b90e4(Ov002CardWord *dst, const Ov002CardWord *src);
void func_ov002_021c2c54(int player, u16 id)
{
    int i;
    for (i = data_ov002_022cf08c.players[player & 1].removedCount - 1; i >= 0; i--) {
        Ov002CardWord *card = &data_ov002_022cf08c.players[player & 1].removed[i];
        if (id == card->index * 2 + card->player) {
            func_ov002_021b90e4(&data_ov002_022cf08c.players[player & 1].removed[data_ov002_022cf08c.players[player & 1].removedCount], &data_ov002_022cf08c.players[player & 1].removed[i]);
            data_ov002_022cf08c.players[player & 1].removedValues[data_ov002_022cf08c.players[player & 1].removedCount] = data_ov002_022cf08c.players[player & 1].removedValues[i];
            while (i < data_ov002_022cf08c.players[player & 1].removedCount) {
                func_ov002_021b90e4(&data_ov002_022cf08c.players[player & 1].removed[i], &data_ov002_022cf08c.players[player & 1].removed[i + 1]);
                data_ov002_022cf08c.players[player & 1].removedValues[i] = data_ov002_022cf08c.players[player & 1].removedValues[i + 1];
                i++;
            }
            return;
        }
    }
}

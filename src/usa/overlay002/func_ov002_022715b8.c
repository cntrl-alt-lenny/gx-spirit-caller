#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

int func_ov002_022715b8(unsigned int player, int kind, int idx) {
    Ov002Selection *cur = &data_ov002_022cd220;
    if (player == cur->player && kind == 0xb) {
        Ov002CardWord *s = data_ov002_022cf08c.players[player & 1].hand;
        if (cur->index != s[idx].index * 2 + s[idx].player) {
            return 0x800;
        }
    }
    return 0;
}

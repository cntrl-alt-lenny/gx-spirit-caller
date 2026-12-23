#include "../game/ov002_duel.h"

extern unsigned int func_0202b824(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021b3ef8(int arg0, int arg1, int arg2, int arg3);
int func_ov002_021fef30(int player, int remaining, int excluded, int kind) {
    u32 i = 0;
    if (i < data_ov002_022cf08c.players[player & 1].handCount) {
    Ov002CardWord *entry;
    Ov002Player *state = &data_ov002_022cf08c.players[player & 1];
    entry = state->hand;
    do {
        int id = entry->id;
        int allowed = id > 0;
        if (excluded == entry->index * 2 + entry->player) allowed = 0;
        switch (kind) {
        case 0: break;
        case 7:
            if (func_0202b824(id) != 0x16) allowed = 0;
            break;
        case 8:
            if (func_0202b824(id) != 0x17) allowed = 0;
            break;
        default:
            if (func_0202e1e0(id) == 0) allowed = 0;
            break;
        }
        if (func_ov002_021b3ef8(player, 11, 0x12a1, entry->index * 2 + entry->player) != 0) allowed = 0;
        if (allowed) remaining--;
        i++;
        entry++;
    } while (i < state->handCount);
    }
    return remaining <= 0;
}

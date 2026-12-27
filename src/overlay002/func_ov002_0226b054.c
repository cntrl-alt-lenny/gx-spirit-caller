#include "game/ov002_turn.h"

/* Deck counts begin at this label, one player record apart. */
extern char data_ov002_022cf17c[];

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void func_ov002_0226b054(int player) {
    if (*(int *)((char *)data_ov002_022cf17c + ((1 - player) & 1) * sizeof(Ov002Player)) == 0) {
        return;
    }
    Ov002_StartPlayerRequest(player, 8, 0, 0);
}

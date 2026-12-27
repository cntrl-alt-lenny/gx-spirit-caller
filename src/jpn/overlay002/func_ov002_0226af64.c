#include "../game/ov002_turn.h"

/* Deck counts begin at this label, one player record apart. */
extern char data_ov002_022cf09c[];

extern void Ov002_StartPlayerRequest(int player, int kind, u16 first, u16 second);

void func_ov002_0226af64(int player) {
    if (*(int *)((char *)data_ov002_022cf09c + ((1 - player) & 1) * sizeof(Ov002Player)) == 0) {
        return;
    }
    Ov002_StartPlayerRequest(player, 8, 0, 0);
}

#include "../game/ov002_duel.h"

typedef struct {
    u16 f0;
    u16 side : 1;
    u16 pad2 : 15;
    u16 f4;
    u16 pad6 : 8;
    u16 mode : 8;
    u16 f8;
    u16 slot;
} State;
typedef struct { char pad[0x48c]; State *state; } Global;
extern Global data_ov002_022ce1a8;

extern int Card_IsMonster(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
int Ov002_GetHandActionByCardKind(int side, int kind, int slot) {
    State *state = data_ov002_022ce1a8.state;
    int card;
    int flag;
    if (side == state->side && kind == 0xb) {
        card = data_ov002_022cf08c.players[side & 1].hand[slot].id;
        flag = 0;
        switch (state->mode) {
        case 0:
            if (Card_IsMonster(card) && func_ov002_021ca360(side, card)) flag = 1;
            else flag = 0;
            break;
        case 1:
            flag = Card_IsMonster(card) == 0;
            break;
        case 2:
            if (Card_IsMonster(card) == 0 && slot != data_ov002_022ce1a8.state->slot) flag = 1;
            else flag = 0;
            break;
        }
        if (flag) return 0x800;
    }
    return 0;
}

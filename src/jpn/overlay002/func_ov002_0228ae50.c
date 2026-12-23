#include "../game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short side : 1;
    unsigned short slot : 5;
    unsigned short rest2 : 10;
    unsigned short rest4 : 6;
    unsigned short value : 9;
    unsigned short rest5 : 1;
} Card;

extern unsigned int func_0202b86c(int id);
extern int func_0202e1e0(int x);
int func_ov002_0228ae50(Card *self, Card *arg) {
    if (arg == 0) return 0;
    if (arg->side == self->side && arg->slot >= 5 && arg->slot < 10) {
        Ov002CardWord *s = &data_ov002_022cf08c.players[arg->side & 1].slots[arg->slot].card;
        if (s->index * 2 + s->player == arg->value &&
            func_0202e1e0(arg->id) == 0 &&
            func_0202b86c(arg->id) != 3 &&
            func_0202b86c(arg->id) != 4) {
            switch (arg->id) {
            case 0x1102: case 0x1231: case 0x1238:
            case 0x1400: case 0x1514: case 0x159c:
                return 0;
            default: return 1;
            }
        }
    }
    return 0;
}

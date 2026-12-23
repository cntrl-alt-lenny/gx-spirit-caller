#include "../game/ov002_duel.h"

extern int func_0202df24(int, int);
extern int func_ov002_021bad9c(int, int, int);
extern int func_ov002_021baf88(int);
extern int func_ov002_021c3304(int, int, int);
extern int func_ov002_021ca360(int, int);
extern void func_ov002_02253370(int, int, int);
void func_ov002_02250a5c(int player, int unused, int card) {
    unsigned int i = 0;
    if (data_ov002_022cf08c.players[player & 1].deckCount > i) {
        Ov002CardWord *e = data_ov002_022cf08c.players[player & 1].deck;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            if (func_0202df24(e->id, card) != 0 && func_ov002_021ca360(player, card) != 0)
                func_ov002_02253370(player, 13, i);
            i++;
            e++;
        } while (i < base->deckCount);
    }
    if (func_ov002_021baf88(0x159d) == 0 || func_ov002_021bad9c(player, 0x158b, -1) != 0) {
        i = 0;
        if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
            Ov002CardWord *e = data_ov002_022cf08c.players[player & 1].grave;
            Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
            do {
                if (func_0202df24(e->id, card) != 0 && func_ov002_021c3304(player, player, i) != 0)
                    func_ov002_02253370(player, 14, i);
                i++;
                e++;
            } while (i < base->graveCount);
        }
    }
    i = 0;
    if (data_ov002_022cf08c.players[player & 1].handCount > i) {
        Ov002CardWord *e = data_ov002_022cf08c.players[player & 1].hand;
        Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
        do {
            if (func_0202df24(e->id, card) != 0 && func_ov002_021ca360(player, card) != 0)
                func_ov002_02253370(player, 11, i);
            i++;
            e++;
        } while (i < base->handCount);
    }
}

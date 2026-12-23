#include "../game/ov002_duel.h"

extern int func_0202e6a0(int id);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_0224cd30(int player, int arg1, int mode) {
    if (mode == 1) {
        unsigned int idx = 0;
        if (data_ov002_022cf08c.players[player & 1].deckCount > idx) {
            Ov002CardWord *row = data_ov002_022cf08c.players[player & 1].deck;
            Ov002Player *base = &data_ov002_022cf08c.players[player & 1];
            do {
                if (func_0202e6a0(row->id))
                    func_ov002_02253370(player, 13, idx);
                idx++;
                row++;
            } while (idx < base->deckCount);
        }
    } else {
        Ov002CardWord *row;
        char *base;
        unsigned int idx = 0;
        if (data_ov002_022cf08c.players[player & 1].graveCount > idx) {
            row = data_ov002_022cf08c.players[player & 1].grave;
            base = (char *)&data_ov002_022cf08c.players[player & 1];
            do {
                if (func_0202e6a0(row->id))
                    func_ov002_02253370(player, 14, idx);
                idx++;
                row++;
            } while (idx < *(unsigned int *)(base + 0x14));
        }
    }
}

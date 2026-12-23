#include "../game/ov002_duel.h"

extern int func_ov002_021ca310(int arg0, int arg1);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224b3b4(int player, int id) {
    int other;
    unsigned int idx;
    Ov002Player *base;
    Ov002CardWord *row;
    switch (id) {
    case 0x1507: other = 0x1508; break;
    case 0x1508: other = 0x1507; break;
    }
    idx = 0;
    if (data_ov002_022cf08c.players[player & 1].extraCount > idx) {
        row = data_ov002_022cf08c.players[player & 1].extra;
        base = &data_ov002_022cf08c.players[player & 1];
        do {
            if (row->id == other) {
                if (func_ov002_021ca310(player, other) != 0) {
                    func_ov002_02253370(player, 12, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->extraCount);
    }
}

#include "../game/ov002_duel.h"

extern unsigned int func_0202b854(int id);
extern int func_02031630(int x);
extern int func_ov002_021ca310(int arg0, int arg1);
extern int func_02030b30(int a0);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_02252cb0(int player) {
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = data_ov002_022cf08c.players[b0].extraCount;
    if (cnt > idx) {
        Ov002CardWord *row = data_ov002_022cf08c.players[b0].extra;
        Ov002Player *base = &data_ov002_022cf08c.players[b0];
        do {
            int id = row->id;
            if ((int)func_0202b854(id) <= 5 && func_02031630(id) != 0 && func_ov002_021ca310(player, id) != 0 && func_02030b30(id) != 0) {
                func_ov002_02253370(player, 12, idx);
            }
            idx++;
            row++;
        } while (idx < base->extraCount);
    }
}

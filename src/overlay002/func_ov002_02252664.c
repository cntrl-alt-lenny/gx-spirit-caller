#include "game/ov002_duel.h"

extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b890(int id);
extern int func_ov002_021ca3f0(int arg0, int arg1);
extern int func_ov002_0223c918(int a, int b);
extern void func_ov002_0224fb58(int player, int arg1, int mode);
extern void func_ov002_02253458(int player, int kind, int idx);
void func_ov002_02252664(int player, int arg1, int mode) {
    if (mode == 0) {
        u32 i;
        Ov002CardWord *card;
        u32 count = data_ov002_022cf16c.players[player & 1].extraCount;
        i = 0;
        if (i < count) {
            card = data_ov002_022cf16c.players[player & 1].extra;
            do {
                int id = card->id;
                if (func_0202b890(id) == 2 && func_0202b878(id) == 7 &&
                    func_ov002_021ca3f0(player, id) != 0 && func_ov002_0223c918(player, id) != 0) {
                    func_ov002_02253458(player, 12, i);
                }
                i++;
                card++;
            } while (i < data_ov002_022cf16c.players[player & 1].extraCount);
        }
    } else {
        func_ov002_0224fb58(player, arg1, mode);
    }
}

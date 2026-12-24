#include "game/ov002_duel.h"

extern char data_ov002_022cd524[];
extern int Ov002_CountsAsTwoTributes(int self, int id, int player, int slot);
extern int func_ov002_021c9e14(int arg0);
extern int func_ov002_02271a78(int arg0, int arg1, int arg2);
extern void func_ov002_0227ab9c(int a, int b);
extern int func_ov002_0227d6f8(int a, int card, int mode, int count, unsigned short *list);
extern int func_ov002_0227d8c4(int player, int slot, int flag);
extern int func_ov002_02298a98(int player, int index);

int func_ov002_02298dcc(int player, int index, int flag) {
    u16 list[4];
    int id, n, r, i, slot;
    id = data_ov002_022cf16c.players[player & 1].hand[index].id;
    n = func_ov002_0227d8c4(player, data_ov002_022cf16c.players[player & 1].hand[index].index * 2 + data_ov002_022cf16c.players[player & 1].hand[index].player, flag);
    if (func_ov002_021c9e14(player) == 0) flag = 1;
    i = 0;
    while (i < n) {
        r = func_ov002_0227d6f8(player, id, 0, i, list);
        if (r == -1) return -1;
        if (player == (unsigned char)r) {
            slot = ((u16)r >> 8) & 0xff;
            if (func_ov002_02298a98(player, slot) != 0) {
                func_ov002_0227ab9c(player, slot);
                return 0;
            }
        }
        if (Ov002_CountsAsTwoTributes(player, id, (unsigned char)r, ((u16)r >> 8) & 0xff) != 0) {
            list[i++] = r;
        }
        list[i++] = r;
    }
    data_ov002_022cf16c.selectionPlayer = player;
    data_ov002_022cf16c.selectedPlayer = player;
    data_ov002_022cf16c.selectedCopy = data_ov002_022cf16c.players[player & 1].hand[index].index * 2 + data_ov002_022cf16c.players[player & 1].hand[index].player;
    func_ov002_02271a78(flag == 0, 0, 1);
    *(int *)(data_ov002_022cd524 + 0x1cc) = 0;
    return 1;
}

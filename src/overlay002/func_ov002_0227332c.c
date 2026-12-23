#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int data_ov002_022cd744[];

extern int func_0202b100(int a0);
extern void func_ov002_0229ce5c(char *dst, int format, int text);
extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_022592ec(int arg0);
extern int func_ov002_022593f4(void);
extern int func_ov002_02270de8(int player, int a, int b);
extern void func_ov002_02290500(int player, int selection, int (*callback)(int, int, int));
extern int func_ov002_0229ade0(int a, int b, int c, int d);

int func_ov002_0227332c(void) {
    char message[256];
    switch (data_ov002_022cd300.phase) {
    case 0:
        if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
            func_ov002_02290500(data_ov002_022cd300.player, data_ov002_022cd300.card, func_ov002_02270de8);
        else {
            func_ov002_0229ce5c(message, 0xd2, func_0202b100(data_ov002_022cd300.count + 0x1119));
            func_ov002_021ae400(data_ov002_022cd300.player, (int)message);
            func_ov002_022592ec((int)func_ov002_02270de8);
        }
        data_ov002_022cd300.phase++;
        return 0;
    case 1:
        if (func_ov002_022593f4()) {
            int player = data_ov002_022cf16c.selectedPlayer;
            int sum = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
            func_ov002_0229ade0(0x28, player, sum, data_ov002_022cf16c.players[player & 1].slots[sum].card.index * 2 + data_ov002_022cf16c.players[player & 1].slots[sum].card.player);
            data_ov002_022cd300.list[data_ov002_022cd300.count] = (unsigned char)player | ((unsigned char)sum << 8);
            if (++data_ov002_022cd300.count >= 3) return 1;
            data_ov002_022cd300.phase--;
            return 0;
        }
        return -1;
    }
    return 0;
}

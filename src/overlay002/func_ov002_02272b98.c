#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

struct Phase { unsigned int phase:8; unsigned int rest:24; };
extern struct Phase data_ov002_022cd318;
extern int data_ov002_022cd744[];

extern int func_0202b100(int a0);
extern void func_ov002_0229ce5c(char *dst, int format, int text);
extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_022592ec(int arg0);
extern int func_ov002_022593f4(void);
extern int func_ov002_022705f8(int player, int a, int b);
extern void func_ov002_02290500(int player, int selection, int (*callback)(int,int,int));
extern int func_ov002_0229ade0(int a,int b,int c,int d);
int func_ov002_02272b98(void) {
    char message[256];
    char buffer[256];
    switch (data_ov002_022cd300.phase) {
    case 0:
        if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
            func_ov002_02290500(data_ov002_022cd300.player, data_ov002_022cd300.card, func_ov002_022705f8);
        else {
            func_ov002_0229ce5c(buffer, 0xd1, func_0202b100(data_ov002_022cd300.card));
            func_ov002_0229ce5c(message, (int)buffer, func_0202b100(0x10bc));
            func_ov002_021ae400(data_ov002_022cd300.player, (int)message);
            func_ov002_022592ec((int)func_ov002_022705f8);
        }
        data_ov002_022cd318.phase++;
        return 0;
    case 1: {
        int player;
        int sum;
        Ov002Slot *slot;
        if (!func_ov002_022593f4()) return -1;
        player = data_ov002_022cf16c.selectedPlayer;
        sum = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
        slot = data_ov002_022cf16c.players[player & 1].slots;
        func_ov002_0229ade0(0x28, player, sum, slot[sum].card.index * 2 + slot[sum].card.player);
        data_ov002_022cd300.count = 1;
        data_ov002_022cd300.list[0] = (unsigned char)player | ((unsigned char)sum << 8);
        return 1;
    }
    }
    return 0;
}

#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

struct Phase { unsigned int phase:8; unsigned int rest:24; };
extern struct Phase data_ov002_022cd238;
extern int data_ov002_022cd664[];

extern int func_0202b0ac(int a0);
extern void func_ov002_0229cd4c(char *dst, int format, int text);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_02270508(int player, int a, int b);
extern void func_ov002_022903f0(int player, int selection, int (*callback)(int,int,int));
extern int func_ov002_0229acd0(int a,int b,int c,int d);
int func_ov002_02272aa8(void) {
    char message[256];
    char buffer[256];
    switch (data_ov002_022cd220.phase) {
    case 0:
        if (data_ov002_022cd664[data_ov002_022cd220.player] == 1)
            func_ov002_022903f0(data_ov002_022cd220.player, data_ov002_022cd220.card, func_ov002_02270508);
        else {
            func_ov002_0229cd4c(buffer, 0xd1, func_0202b0ac(data_ov002_022cd220.card));
            func_ov002_0229cd4c(message, (int)buffer, func_0202b0ac(0x10bc));
            func_ov002_021ae320(data_ov002_022cd220.player, (int)message);
            func_ov002_02259204((int)func_ov002_02270508);
        }
        data_ov002_022cd238.phase++;
        return 0;
    case 1: {
        int player;
        int sum;
        Ov002Slot *slot;
        if (!func_ov002_0225930c()) return -1;
        player = data_ov002_022cf08c.selectedPlayer;
        sum = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
        slot = data_ov002_022cf08c.players[player & 1].slots;
        func_ov002_0229acd0(0x28, player, sum, slot[sum].card.index * 2 + slot[sum].card.player);
        data_ov002_022cd220.count = 1;
        data_ov002_022cd220.list[0] = (unsigned char)player | ((unsigned char)sum << 8);
        return 1;
    }
    }
    return 0;
}

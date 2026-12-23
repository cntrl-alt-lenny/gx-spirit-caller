#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int data_ov002_022cd664[];

extern int func_0202b0ac(int a0);
extern void func_ov002_0229cd4c(char *dst, int format, int text);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_02270cf8(int player, int a, int b);
extern void func_ov002_022903f0(int player, int selection, int (*callback)(int, int, int));
extern int func_ov002_0229acd0(int a, int b, int c, int d);

int func_ov002_0227323c(void) {
    char message[256];
    switch (data_ov002_022cd220.phase) {
    case 0:
        if (data_ov002_022cd664[data_ov002_022cd220.player] == 1)
            func_ov002_022903f0(data_ov002_022cd220.player, data_ov002_022cd220.card, func_ov002_02270cf8);
        else {
            func_ov002_0229cd4c(message, 0xd2, func_0202b0ac(data_ov002_022cd220.count + 0x1119));
            func_ov002_021ae320(data_ov002_022cd220.player, (int)message);
            func_ov002_02259204((int)func_ov002_02270cf8);
        }
        data_ov002_022cd220.phase++;
        return 0;
    case 1:
        if (func_ov002_0225930c()) {
            int player = data_ov002_022cf08c.selectedPlayer;
            int sum = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            func_ov002_0229acd0(0x28, player, sum, data_ov002_022cf08c.players[player & 1].slots[sum].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[sum].card.player);
            data_ov002_022cd220.list[data_ov002_022cd220.count] = (unsigned char)player | ((unsigned char)sum << 8);
            if (++data_ov002_022cd220.count >= 3) return 1;
            data_ov002_022cd220.phase--;
            return 0;
        }
        return -1;
    }
    return 0;
}

#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

extern int data_ov002_022cd664[];

extern int func_ov002_021ae3a4(int x);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_02271518(int arg0, int arg1, int arg2);
extern int func_ov002_022719c4(void);
extern void func_ov002_022903f0(int player, int kind, int (*callback)());
extern int func_ov002_0229acd0(int a, int b, int c, int d);

int func_ov002_02274790(void) {
    if (data_ov002_022cd220.flag1) {
        switch (data_ov002_022cd220.phase) {
        case 0:
            data_ov002_022cd220.phase++;
        case 1:
            if (data_ov002_022cd664[data_ov002_022cd220.player] == 1)
                data_ov002_022cf08c.dialogResult = 1;
            else
                func_ov002_021ae3a4(1);
            data_ov002_022cd220.count = 0;
            data_ov002_022cd220.phase++;
            return 0;
        case 2:
            if (data_ov002_022cf08c.dialogResult == 0) return -1;
            if (data_ov002_022cd664[data_ov002_022cd220.player] == 1)
                func_ov002_022903f0(data_ov002_022cd220.player, data_ov002_022cd220.card, func_ov002_02271518);
            else
                func_ov002_02259204((int)func_ov002_02271518);
            data_ov002_022cd220.phase++;
            return 0;
        case 3:
            if (func_ov002_0225930c()) {
                int player = data_ov002_022cf08c.selectedPlayer;
                int sum = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
                func_ov002_0229acd0(0x28, player, sum, data_ov002_022cf08c.players[player & 1].slots[sum].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[sum].card.player);
                data_ov002_022cd220.list[data_ov002_022cd220.count++] = (u8)player | ((u8)sum << 8);
                data_ov002_022cd220.phase++;
                data_ov002_022cd220.savedCard = data_ov002_022cd220.card;
                return 1;
            }
            func_ov002_0229acd0(0x29, 0, 0, 0);
            data_ov002_022cd220.phase = 1;
            return 0;
        }
        return 0;
    }
    return func_ov002_022719c4();
}

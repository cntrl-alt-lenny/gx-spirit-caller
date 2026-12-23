#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int data_ov002_022cd744[];

extern int func_ov002_021ae484(int x);
extern void func_ov002_022592ec(int arg0);
extern int func_ov002_022593f4(void);
extern int func_ov002_02271608(int arg0, int arg1, int arg2);
extern int func_ov002_02271ab4(void);
extern void func_ov002_02290500(int player, int kind, int (*callback)());
extern int func_ov002_0229ade0(int a, int b, int c, int d);

int func_ov002_02274880(void) {
    if (data_ov002_022cd300.flag1) {
        switch (data_ov002_022cd300.phase) {
        case 0:
            data_ov002_022cd300.phase++;
        case 1:
            if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
                data_ov002_022cf16c.dialogResult = 1;
            else
                func_ov002_021ae484(1);
            data_ov002_022cd300.count = 0;
            data_ov002_022cd300.phase++;
            return 0;
        case 2:
            if (data_ov002_022cf16c.dialogResult == 0) return -1;
            if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
                func_ov002_02290500(data_ov002_022cd300.player, data_ov002_022cd300.card, func_ov002_02271608);
            else
                func_ov002_022592ec((int)func_ov002_02271608);
            data_ov002_022cd300.phase++;
            return 0;
        case 3:
            if (func_ov002_022593f4()) {
                int player = data_ov002_022cf16c.selectedPlayer;
                int sum = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
                func_ov002_0229ade0(0x28, player, sum, data_ov002_022cf16c.players[player & 1].slots[sum].card.index * 2 + data_ov002_022cf16c.players[player & 1].slots[sum].card.player);
                data_ov002_022cd300.list[data_ov002_022cd300.count++] = (u8)player | ((u8)sum << 8);
                data_ov002_022cd300.phase++;
                data_ov002_022cd300.savedCard = data_ov002_022cd300.card;
                return 1;
            }
            func_ov002_0229ade0(0x29, 0, 0, 0);
            data_ov002_022cd300.phase = 1;
            return 0;
        }
        return 0;
    }
    return func_ov002_02271ab4();
}

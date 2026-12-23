#include "game/ov002_duel.h"

extern int data_ov002_022cd744[];

extern int data_ov002_022cd524;
extern void func_ov002_021ae6d0(int arg0, int arg1, int arg2, int arg3);
extern unsigned int func_ov002_021b00d0(unsigned int x);
extern int func_ov002_0227b0b8(int player, int count, int mode);

int func_ov002_0226d538(int player, int id, int amount) {
    int value;
    int limit;
    int raw;
    switch (data_ov002_022cf16c.requestState) {
    case 0:
        data_ov002_022cf16c.requestState++;
        return 0;
    case 1:
        switch (id) {
        case 0x14be:
            if (data_ov002_022cd744[player] == 1)
                data_ov002_022cf16c.dialogResult = amount;
            else
                func_ov002_021ae6d0(0x12d, 0x12f, 1, amount);
            break;
        case 0x159a:
            if (data_ov002_022cd744[player] == 1)
                data_ov002_022cf16c.dialogResult = func_ov002_021b00d0(4) + 4;
            else
                func_ov002_021ae6d0(0x118, 0x130, 1, 12);
            break;
        case 0x1766:
            raw = data_ov002_022cf16c.players[player & 1].lifePoints - 1;
            if (raw > 0xffff) raw = 0xffff;
            value = raw / 1000;
            if (data_ov002_022cd744[player] == 1) {
                data_ov002_022cd524 = player;
                limit = (func_ov002_0227b0b8(1-player, -1, 0) + 999) / 1000;
                if (limit <= 3) limit = 3;
                if (value >= limit) value = limit;
                data_ov002_022cf16c.dialogResult = value;
            } else {
                func_ov002_021ae6d0(0x12d, 0x12e, 1, value);
            }
            break;
        }
        data_ov002_022cf16c.requestState++;
        return 0;
    default:
        data_ov002_022cf16c.replyValues[0] = data_ov002_022cf16c.dialogResult;
        return 1;
    }
}

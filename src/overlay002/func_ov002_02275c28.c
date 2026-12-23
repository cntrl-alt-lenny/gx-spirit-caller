/* func_ov002_02275c28: let the player pick two or three cards, one at a time, and then apply the effect
 * to all of them at once. The answer to each request is kept in the selection's list. */
#include "game/ov002_selection.h"

struct Command { char pad[0xd70]; int player, slot, offset; };
struct Card { u16 id; u16 player : 1; u16 rest : 15; u32 unk4[5]; };
extern int data_ov002_022cd744[];
extern struct Command data_ov002_022d016c;
extern void func_ov002_021ae400(int a, int b);
extern int func_ov002_021ded1c(int a, int b);
extern void func_ov002_022592ec(int arg0);
extern int func_ov002_022593f4(void);
extern int func_ov002_02275ab4(int player, int arg1, int arg2);
extern void func_ov002_02290500(int player, int kind, int (*callback)(int, int, int));

int func_ov002_02275c28(void) {
    switch (data_ov002_022cd300.phase) {
    case 0:
        data_ov002_022cd300.count = 0;
        func_ov002_021ae400(data_ov002_022cd300.player, 0x3a);
    case 2:
        if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
            func_ov002_02290500(data_ov002_022cd300.player, data_ov002_022cd300.card, func_ov002_02275ab4);
        else
            func_ov002_022592ec((int)func_ov002_02275ab4);
        data_ov002_022cd300.phase = 1;
        return 0;
    case 1:
        if (func_ov002_022593f4()) {
            int limit;
            data_ov002_022cd300.list[data_ov002_022cd300.count++] =
                (u8)data_ov002_022d016c.player | ((u8)(data_ov002_022d016c.slot + data_ov002_022d016c.offset) << 8);
            switch (data_ov002_022cd300.card) {
            case 0x19c8: limit = 2; break;
            default: limit = 3; break;
            }
            if (data_ov002_022cd300.count >= limit) {
                data_ov002_022cd300.phase = 10;
                return 0;
            }
            data_ov002_022cd300.phase++;
            return 0;
        }
        return -1;
    case 10: {
        struct Card card = {0};
        int i;
        int mask = 0;
        card.player = data_ov002_022cd300.player;
        for (i = 0; i < data_ov002_022cd300.count; i++) {
            u16 key = data_ov002_022cd300.list[i];
            mask |= 1 << ((u8)(key >> 8) + ((u8)key << 4));
        }
        func_ov002_021ded1c((int)&card, mask);
        data_ov002_022cd300.count = 0;
        data_ov002_022cd300.phase++;
        return 0;
    }
    case 11:
        return 1;
    }
    return 0;
}

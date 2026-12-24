/* func_ov002_02275b38: let the player pick two or three cards, one at a time, and then apply the effect
 * to all of them at once. The answer to each request is kept in the selection's list. */
#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"

struct Card { u16 id; u16 player : 1; u16 rest : 15; u32 unk4[5]; };
extern int data_ov002_022cd664[];

extern void func_ov002_021ae320(int a, int b);
extern int Ov002_SendSlotsToGrave(int a, int b);
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_022759c4(int player, int arg1, int arg2);
extern void Ov002_AiPickTarget(int player, int kind, int (*callback)(int, int, int));

int func_ov002_02275b38(void) {
    switch (data_ov002_022cd220.phase) {
    case 0:
        data_ov002_022cd220.count = 0;
        func_ov002_021ae320(data_ov002_022cd220.player, 0x3a);
    case 2:
        if (data_ov002_022cd664[data_ov002_022cd220.player] == 1)
            Ov002_AiPickTarget(data_ov002_022cd220.player, data_ov002_022cd220.card, func_ov002_022759c4);
        else
            func_ov002_02259204((int)func_ov002_022759c4);
        data_ov002_022cd220.phase = 1;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            int limit;
            data_ov002_022cd220.list[data_ov002_022cd220.count++] =
                (u8)data_ov002_022cf08c.selectedPlayer | ((u8)(data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex) << 8);
            switch (data_ov002_022cd220.card) {
            case 0x19c8: limit = 2; break;
            default: limit = 3; break;
            }
            if (data_ov002_022cd220.count >= limit) {
                data_ov002_022cd220.phase = 10;
                return 0;
            }
            data_ov002_022cd220.phase++;
            return 0;
        }
        return -1;
    case 10: {
        struct Card card = {0};
        int i;
        int mask = 0;
        card.player = data_ov002_022cd220.player;
        for (i = 0; i < data_ov002_022cd220.count; i++) {
            u16 key = data_ov002_022cd220.list[i];
            mask |= 1 << ((u8)(key >> 8) + ((u8)key << 4));
        }
        Ov002_SendSlotsToGrave((int)&card, mask);
        data_ov002_022cd220.count = 0;
        data_ov002_022cd220.phase++;
        return 0;
    }
    case 11:
        return 1;
    }
    return 0;
}

/* func_ov002_021ca840: handle the command that starts an attack: set up the battle and the effects that
 * wait for one. */
#include "game/ov002_battle.h"
#include "game/ov002_duel.h"

typedef struct { u16 flags, slot, targetSlot, target; char pad[0x804]; int active, phase; } State;
extern State data_ov002_022ce950;
extern void func_ov002_021b212c(int idx, int val, int flag);
extern void func_ov002_021b1f20(int a0, int a1, int a2, int a3, int a4);
extern int func_ov002_021b3014(int arg0, int arg1, int arg2);
extern int func_ov002_021b9ecc(int player, int idx);
extern int func_0202f9e8(int x);
extern void func_ov002_021c9b2c(int arg0, int arg1, int arg2);
extern void func_ov002_021c9af0(int bit, int set);
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern int func_ov002_0229c7f8(int arg);
void func_ov002_021ca840(void) {
    int i;
    int player = (data_ov002_022ce950.flags & 0x8000) ? 1 : 0;
    int slot = data_ov002_022ce950.slot;
    int targetSlot = data_ov002_022ce950.targetSlot;
    int target = data_ov002_022ce950.target;
    if (data_ov002_022ce950.phase == 0) {
        int value = data_ov002_022cf16c.players[player & 1].slots[slot].card.index * 2 + data_ov002_022cf16c.players[player & 1].slots[slot].card.player;
        int tvalue = data_ov002_022cf16c.players[target & 1].slots[targetSlot].card.index * 2 + data_ov002_022cf16c.players[target & 1].slots[targetSlot].card.player;
        data_ov002_022cd3f4.direct = 0;
        data_ov002_022cd3f4.player = player;
        data_ov002_022cd3f4.other = target;
        data_ov002_022cd3f4.slot = slot;
        data_ov002_022cd3f4.otherSlot = targetSlot;
        data_ov002_022cd3f4.packed = value;
        data_ov002_022cd3f4.unk24 = 0;
        data_ov002_022cd3f4.sides[1 - player].packed = tvalue;
        func_ov002_021b212c(data_ov002_022cf16c.players[player & 1].slots[11].chain, 0x1846, 1);
        if (data_ov002_022cf16c.players[target & 1].slots[targetSlot].active == 0 && data_ov002_022cf16c.players[target & 1].slots[targetSlot].value != 0) {
            if (func_ov002_021b3014(player, slot, 0x1846) != 0) func_ov002_021b1f20(player, 11, 4, 0x1846, 0);
            switch (func_ov002_021b9ecc(player, slot)) {
            case 0x1433:
                if ((data_ov002_022cf16c.players[player & 1].slots[slot].active & ~((data_ov002_022cf16c.players[player & 1].slots[slot].flags >> 6) & 1) & ~(((data_ov002_022cf16c.players[player & 1].slots[slot].flags >> 1) | (data_ov002_022cf16c.players[player & 1].slots[slot].flags >> 2)) & 1)) && func_0202f9e8(data_ov002_022cf16c.players[target & 1].slots[targetSlot].card.id) == 1)
                    func_ov002_021b1f20(target, targetSlot, 3, 0x1433, 0);
                break;
            case 0x152d:
                if (player == target) break;
            case 0x178d:
                func_ov002_021b1f20(player, 11, 4, 0x1846, 0);
                break;
            }
        }
        for (i = 0; i <= 4; i++) {
            if (i != slot && func_ov002_021b9ecc(player, i) == 0x1a79) data_ov002_022cf16c.players[player & 1].slots[i].counter = 0;
        }
        func_ov002_021c9b2c(player, 0x12, 1);
        func_ov002_021c9af0(1, 1);
        func_ov002_0229ade0(11, slot, target, targetSlot);
        data_ov002_022ce950.phase++;
    }
    if (func_ov002_0229c7f8(11) == 0) data_ov002_022ce950.active = 0;
}

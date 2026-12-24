/* Ov002_CommandAttackMonster: handle the command that starts an attack: set up the battle and the effects that
 * wait for one. */
#include "../game/ov002_battle.h"
#include "../game/ov002_duel.h"

typedef struct { u16 flags, slot, targetSlot, target; char pad[0x804]; int active, phase; } State;
extern State data_ov002_022ce870;
extern void func_ov002_021b204c(int idx, int val, int flag);
extern void func_ov002_021b1e40(int a0, int a1, int a2, int a3, int a4);
extern int func_ov002_021b2f34(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int Card_GetFlipKind(int x);
extern void Ov002_SetPlayerFlag(int arg0, int arg1, int arg2);
extern void Ov002_SetDuelFlag(int bit, int set);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandAttackMonster(void) {
    int i;
    int player = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
    int slot = data_ov002_022ce870.slot;
    int targetSlot = data_ov002_022ce870.targetSlot;
    int target = data_ov002_022ce870.target;
    if (data_ov002_022ce870.phase == 0) {
        int value = data_ov002_022cf08c.players[player & 1].slots[slot].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[slot].card.player;
        int tvalue = data_ov002_022cf08c.players[target & 1].slots[targetSlot].card.index * 2 + data_ov002_022cf08c.players[target & 1].slots[targetSlot].card.player;
        gOv002_Battle.direct = 0;
        gOv002_Battle.player = player;
        gOv002_Battle.other = target;
        gOv002_Battle.slot = slot;
        gOv002_Battle.otherSlot = targetSlot;
        gOv002_Battle.packed = value;
        gOv002_Battle.unk24 = 0;
        gOv002_Battle.sides[1 - player].packed = tvalue;
        func_ov002_021b204c(data_ov002_022cf08c.players[player & 1].slots[11].chain, 0x1846, 1);
        if (data_ov002_022cf08c.players[target & 1].slots[targetSlot].active == 0 && data_ov002_022cf08c.players[target & 1].slots[targetSlot].value != 0) {
            if (func_ov002_021b2f34(player, slot, 0x1846) != 0) func_ov002_021b1e40(player, 11, 4, 0x1846, 0);
            switch (Ov002_GetSlotCardId(player, slot)) {
            case 0x1433:
                if ((data_ov002_022cf08c.players[player & 1].slots[slot].active & ~((data_ov002_022cf08c.players[player & 1].slots[slot].flags >> 6) & 1) & ~(((data_ov002_022cf08c.players[player & 1].slots[slot].flags >> 1) | (data_ov002_022cf08c.players[player & 1].slots[slot].flags >> 2)) & 1)) && Card_GetFlipKind(data_ov002_022cf08c.players[target & 1].slots[targetSlot].card.id) == 1)
                    func_ov002_021b1e40(target, targetSlot, 3, 0x1433, 0);
                break;
            case 0x152d:
                if (player == target) break;
            case 0x178d:
                func_ov002_021b1e40(player, 11, 4, 0x1846, 0);
                break;
            }
        }
        for (i = 0; i <= 4; i++) {
            if (i != slot && Ov002_GetSlotCardId(player, i) == 0x1a79) data_ov002_022cf08c.players[player & 1].slots[i].counter = 0;
        }
        Ov002_SetPlayerFlag(player, 0x12, 1);
        Ov002_SetDuelFlag(1, 1);
        func_ov002_0229acd0(11, slot, target, targetSlot);
        data_ov002_022ce870.phase++;
    }
    if (Ov002_IsScreenCommandBusy(11) == 0) data_ov002_022ce870.active = 0;
}

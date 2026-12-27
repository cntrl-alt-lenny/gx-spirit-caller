#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int data_ov002_022cd65c[];
extern int gOv002_Battle[];
extern unsigned short gOv002_SavedBattleSlots[];
extern unsigned short gOv002_SavedTargetSlot[];
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_IsHandOpen(int a0);
int func_ov002_021c97ac(int player, int area, int index) {
    int sum;
    unsigned short *p;
    switch (area) {
    case EXTRA_DECK: return 0;
    case DECK: {
        Ov002CardWord *c = &data_ov002_022cf08c.players[player & 1].deck[index];
        return Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, 0x12a1, c->index * 2 + c->player)
                ^ ((data_ov002_022cf08c.flags >> 2) & 1);
    }
    case GRAVE: return 1;
    case REMOVED: {
        int v = data_ov002_022cf08c.players[player & 1].removedValues[index];
        switch (v & 0xff) {
        case 0x80: return 0;
        case 0x40: return ((v >> 8) & 0xff) >> 1 & 1;
        default: return 1;
        }
    }
    case HAND:
        if (player == data_ov002_022cd65c[1] || Ov002_IsHandOpen(player)) return 1;
        return 0;
    }
    sum = area + index;
    if (sum > FIELD_SLOT) {
        if (player == gOv002_Battle[0] && area == gOv002_Battle[7]) p = gOv002_SavedBattleSlots;
        else p = gOv002_SavedTargetSlot;
        return p[4];
    }
    return data_ov002_022cf08c.players[player & 1].slots[sum].active;
}

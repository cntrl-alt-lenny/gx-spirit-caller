#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Ov002_GetTrapImmunityMask(int self, int idx);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_HasFaceUpToon(int player);
int Ov002_PassesDirectAttackRestrictions(int player, int slot) {
    int state = Ov002_GetTrapImmunityMask(player,slot);
    unsigned int v = data_ov002_022cf08c.players[player & 1].slots[slot].flags;
    unsigned int h = data_ov002_022cf08c.players[player & 1].slots[slot].active;
    if ((h & ~((v >> 6) & 1)) & ~(((v >> 1) | (v >> 2)) & 1)) {
        switch (Ov002_GetSlotCardId(player,slot)) {
        case 0x147d: return 0;
        case 0x1505: case 0x1644: case 0x1958: case 0x1a4e:
            if ((data_ov002_022cf08c.players[player & 1].slots[slot].flags >> 22) & 1) return 0;
            if (Ov002_GetSlotEffectValue(player,slot,0x1505) != -1) return 0;
            break;
        case 0x127d: case 0x127e: case 0x127f: case 0x12a5: case 0x154a:
            if (Ov002_HasFaceUpToon(1-player) != 0) return 0;
            break;
        case 0x1a79:
            if (data_ov002_022cf08c.players[player & 1].slots[slot].counter != 0) {
                if (Ov002_GetSlotEffectValue(player,slot,0x1505) == 1) return 0;
            }
            break;
        }
    }
    if (Ov002_SlotHasEffect(player,PLAYER_EFFECTS,0x15ff) != 0) {
        if (Ov002_GetSlotEffectValue(1-player,PLAYER_EFFECTS,0x15ff) != -1) return 0;
    }
    if ((state & 2) <= 0) {
        int i;
        Ov002Slot *s;
        int other = 1-player;
        s = data_ov002_022cf08c.players[other & 1].slots;
        for (i=0; i<=4; i++,s++) {
            if (s->card.id != 0) {
                if (Ov002_SlotHasEffect(other,i,0x17fc) != 0) return 0;
            }
        }
    }
    if (Ov002_SlotHasEffect(player,slot,0x1619) != 0) return 0;
    if (Ov002_SlotHasEffect(player,slot,0x1890) != 0) return 0;
    if (Ov002_SlotHasEffect(player,PLAYER_EFFECTS,0x1669) != 0) return 0;
    return Ov002_SlotHasEffect(player,PLAYER_EFFECTS,0x195b) == 0;
}

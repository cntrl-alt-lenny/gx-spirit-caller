#include "game/card_ids.h"
#include "../game/ov002_duel_info.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern int gOv002_Battle[];
extern unsigned short gOv002_SavedBattleSlots[];
extern unsigned short gOv002_SavedTargetSlot[];
int Ov002_IsCardVisible(int player, int area, int index) {
    int sum;
    unsigned short *p;
    switch (area) {
    case EXTRA_DECK: return 0;
    case DECK: {
        Ov002CardWord *c = &gOv002_Duel.players[player & 1].deck[index];
        return Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                c->index * 2 + c->player)
                ^ ((gOv002_Duel.flags >> 2) & 1);
    }
    case GRAVE: return 1;
    case REMOVED: {
        int v = gOv002_Duel.players[player & 1].removedValues[index];
        switch (v & 0xff) {
        case 0x80: return 0;
        case 0x40: return ((v >> 8) & 0xff) >> 1 & 1;
        default: return 1;
        }
    }
    case HAND:
        if (player == gOv002_DuelInfo.localPlayer || Ov002_IsHandOpen(player)) return 1;
        return 0;
    }
    sum = area + index;
    if (sum > FIELD_SLOT) {
        if (player == gOv002_Battle[0] && area == gOv002_Battle[7]) p = gOv002_SavedBattleSlots;
        else p = gOv002_SavedTargetSlot;
        return p[4];
    }
    return gOv002_Duel.players[player & 1].slots[sum].active;
}

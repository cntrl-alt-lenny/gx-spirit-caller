#include "../game/ov002_duel.h"
#include "../game/ov002_turn_view.h"
#include "game/ov002_areas.h"
#include "../game/ov002_slot_effects.h"

extern int gOv002_Battle[];
extern char gOv002_SavedBattleSlots[];
extern char gOv002_SavedTargetSlot[];
struct Ov002CardWord;

void Ov002_RemoveCardAt(int player, int kind, int extra) {
    struct Ov002CardWord *p = Ov002_GetCardWord(player, kind, extra);
    int sum;
    switch (kind) {
    case EXTRA_DECK:
        Ov002_RemoveExtraDeckCardByWord(player, p);
        return;
    case DECK:
        Ov002_RemoveDeckCardByWord(player, p);
        return;
    case GRAVE:
        Ov002_RemoveLastGraveCardByWord(player, p);
        Ov002_ClearEffectsReferringToCopy(p);
        return;
    case REMOVED:
        Ov002_RemoveRemovedCardByWord(player, p);
        Ov002_ClearEffectsReferringToCopy(p);
        return;
    case HAND:
        Ov002_RemoveFromHand(player, p);
        return;
    }
    sum = kind + extra;
    if (sum > FIELD_SLOT) {
        Ov002_ClearSlotAndEffects(player == gOv002_Battle[0] && kind == gOv002_Battle[7] ? gOv002_SavedBattleSlots : gOv002_SavedTargetSlot);
    } else {
        Ov002_RemoveLinksFromSlot(player, sum);
        Ov002_ClearSlotAndEffects((char *)&gOv002_Duel + (player & 1) * 0x868 + 0x30 + sum * 0x14);
        data_ov002_022d008c.leavingSlots &= ~(1 << (extra + (kind + (player << 4))));
    }
}


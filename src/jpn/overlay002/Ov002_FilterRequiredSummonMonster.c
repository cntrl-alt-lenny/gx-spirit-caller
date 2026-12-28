#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"

extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_IsZoneUsable(int player, int slot);
extern int Ov002_SlotMatchesCardId(int player, int slot, int cardId);
extern int Ov002_CanSlotGoToGrave(int player, int index);

int Ov002_FilterRequiredSummonMonster(int player, int area, int index) {
    int slot = area + index;
    if (player != SUMMON.player) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(SUMMON.player) == 0) {
        if (player != SUMMON.player || Ov002_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    switch (SUMMON.card) {
    case VAMPIRE_GENESIS:
        if (Ov002_SlotMatchesCardId(player, slot, VAMPIRE_LORD)) {
            return PICK_TARGET_MASK;
        }
        break;
    case ELEMENTAL_HERO_NEO_BUBBLEMAN:
        if (Ov002_CanSlotGoToGrave(player, slot) == 0) {
            return 0;
        }
        if (Ov002_SlotMatchesCardId(player, slot, ELEMENTAL_HERO_BUBBLEMAN)) {
            return PICK_TARGET_MASK;
        }
        break;
    }
    return 0;
}

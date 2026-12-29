#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsNinja(int id);

int Ov002_FitsSlotFaceUpTributeForSummon(Ov002Effect *effect, int player, int slot) {
    if (effect->event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 1;
    }
    if (Ov002_CanTribute(effect->player, player, slot) == 0) {
        return 0;
    }
    if (ACTIVE(PLAYER_OFFSET(player), slot) == 0) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
        if (effect->player != player) {
            return 0;
        }
        if (Ov002_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    switch (effect->id) {
    case MULTIPLY:
        return Ov002_SlotMatchesCardName(player, slot, KURIBOH);
    case 0x167d:
        return Ov002_SlotMatchesCardName(player, slot, DARK_MAGICIAN);
    case NINJITSU_ART_OF_TRANSFORMATION:
        return Card_IsNinja(Ov002_GetSlotCardId(player, slot));
    default:
        return 1;
    }
}

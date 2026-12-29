#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

int Ov002_HasLightAndDarkSummonMaterials(int player, int card) {
    int i;
    int hasLight;
    int hasDark;
    Ov002Slot *slot;
    if (Ov002_CanSpecialSummon(player) == 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(player, player) == 0) {
        return 0;
    }
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x14a0) != 0) {
        slot = DUEL.players[player & 1].slots;
        hasLight = 0;
        hasDark = 0;
        for (i = 0; i < MONSTER_SLOTS; i++, slot++) {
            if (slot->card.id != 0) {
                switch (Ov002_GetSlotAttribute(player, i)) {
                case ATTR_LIGHT:
                    hasLight = 1;
                    break;
                case ATTR_DARK:
                    hasDark = 1;
                    break;
                }
            }
        }
        return hasLight != 0 && hasDark != 0;
    } else {
        if (Ov002_CountFreeMonsterZones(player) != 0) {
            if (Ov002_CountListableCards(player, card, 0) > 0 &&
                    Ov002_CountListableCards(player, card, 1) > 0) {
                return 1;
            }
            return 0;
        }
        return 0;
    }
}

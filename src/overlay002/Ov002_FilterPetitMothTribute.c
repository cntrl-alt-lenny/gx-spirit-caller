#include "game/ov002_battle.h"
#include "game/ov002_summon.h"
#include "game/ov002_counters.h"
#include "game/ov002_field_counts.h"
#include "game/ov002_slot_stats.h"
#include "game/ov002_summon_materials.h"
#include "game/ov002_summon_rules.h"

int Ov002_FilterPetitMothTribute(int player, int area, int index) {
    int slot = area + index;
    u16 link;
    int requiredCount = 0;
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    if (Ov002_CanTribute(SUMMON.player, player, slot) == 0) {
        return 0;
    }
    if (Ov002_GetSlotCardId(player, slot) != PETIT_MOTH) {
        return 0;
    }
    if (Ov002_CountFreeMonsterZones(SUMMON.player) == 0) {
        if (SUMMON.player != player) {
            return 0;
        }
        if (Ov002_IsZoneUsable(player, slot) == 0) {
            return 0;
        }
    }
    switch (SUMMON.card) {
    case LARVAE_MOTH:
        requiredCount = 2;
        break;
    case GREAT_MOTH:
        requiredCount = 4;
        break;
    case PERFECTLY_ULTIMATE_GREAT_MOTH:
        requiredCount = 6;
        break;
    }
    link = SLOT(player, slot).chain;
    while (link != 0) {
        Ov002Node *node = &DUEL.nodes[link];
        int type = node->kind;
        link = node->next;
        if (type == 10) {
            int source = node->source;
            int sourcePlayer = (u8)source;
            int sourceSlot = (u8)(source >> 8);
            if (SLOT(sourcePlayer, sourceSlot).card.id == COCOON_OF_EVOLUTION &&
                    ((SLOT(sourcePlayer, sourceSlot).flags >> SLOT_EFFECTS_DISABLED_BIT) & 1) ==
                            0) {
                if (Ov002_GetSlotCounterBelowLimit(sourcePlayer, sourceSlot) >= requiredCount) {
                    return PICK_TARGET_MASK;
                }
            }
        }
    }
    return 0;
}

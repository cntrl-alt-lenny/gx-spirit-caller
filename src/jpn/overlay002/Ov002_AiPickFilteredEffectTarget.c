#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "game/ov002_ai_cards.h"
#include "../game/ov002_effects.h"

extern u32 Ov002_GetSlotMaskWhere(void *effect, Ov002SlotTest test);
extern unsigned int Card_GetLevel(int id);
extern int Card_IsFusion(int id);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
extern void Ov002_ClearSelectionAction(void);
extern int Ov002_AiPickPriorityOrStrongSlot(int player, u32 mask, int excludeConditional);
extern int Ov002_AiPickExpendableSlot(int player, u32 mask, int limitTo1400);
extern int Ov002_AiPickWeakNonPrioritySlot(int player, u32 mask);
extern int Ov002_AiPickMaskedMonsterByStats(int player, u32 mask, int attackOrder,
        int defenceOrder);
extern int Ov002_AiPickSlotByScore(int player, unsigned int mask, Ov002AiScore scoreSlot);
extern int Ov002_AiPickRandomSlot(int player, u32 mask);
extern int Ov002_AiFindLevelUpCard(int player, int slotIndex);
extern int Ov002_AiScoreCard6808Target(int player, int slotIndex);
extern int Ov002_AiScoreByBaseAttack(int player, int slotIndex);
extern int Ov002_AiIsPreviousOpposingLinkTarget(int player, int slotIndex);

/* Records a target among the slots that `filter` allows for the effect being chained, if any. An
 * effect without a rule here, or whose rule finds nothing, gets a random slot, the opponent's before
 * the player's; 0x1a98 instead clears the selection action once targets[2] is set. */
void Ov002_AiPickFilteredEffectTarget(int player, int effectId, Ov002SlotTest filter) {
    int mask;
    int slot, opponent;
    int result = Ov002_GetSlotMaskWhere(EFFECTS.effect, filter);

    AI_STATE.player = player;
    mask = result;
    TURN.selectionPlayer = player;
    switch (effectId) {
    case INSECT_IMITATION:
    case METAMORPHOSIS:
    case SPIRITUAL_EARTH_ART_KUROGANE:
    case ELEMENTAL_HERO_TEMPEST:
        switch (effectId) {
        case SPIRITUAL_EARTH_ART_KUROGANE: {
            int i, bit;
            char *row = ROW_BYTES(player);
            Ov002Slot *monster;

            bit = player * AI_MASK_SHIFT;
            monster = &CURSOR_SLOT(row);
            /* SLOT_ATTACK_USED or SLOT_SECOND_ATTACK_USED: it has attacked this turn */
            for (i = 0; i < MONSTER_SLOTS; i++, bit++, row += sizeof(Ov002Slot), monster++) {
                if ((mask & (1u << bit)) && (((CURSOR_SLOT(row).flags >> 22) & 1) +
                        ((CURSOR_SLOT(row).flags >> 23) & 1)) &&
                        (int)Card_GetLevel(monster->card.id) <= 4) {
                    Ov002_RecordSelectedAction(player, i, 0, AI_TARGET_ACTION);
                    return;
                }
            }
            break;
        }
        case INSECT_IMITATION: {
            int bit = player * AI_MASK_SHIFT;
            int i;

            for (i = 0; i < MONSTER_SLOTS; i++, bit++) {
                if ((mask & (1u << bit)) &&
                        Ov002_CountListableCards(player, effectId, Ov002_GetSlotLevel(player, i))) {
                    Ov002_RecordSelectedAction(player, i, 0, AI_TARGET_ACTION);
                    return;
                }
            }
            break;
        }
        case METAMORPHOSIS: {
            char *row = ROW_BYTES(player);
            int bit = player * AI_MASK_SHIFT;
            Ov002Slot *monster = &CURSOR_SLOT(row);
            int i;

            for (i = 0; i < MONSTER_SLOTS; i++, bit++, monster++) {
                if ((mask & (1u << bit)) && Card_IsFusion(monster->card.id) == 0) {
                    Ov002_RecordSelectedAction(player, i, 0, AI_TARGET_ACTION);
                    return;
                }
            }
            break;
        }
        case ELEMENTAL_HERO_TEMPEST: {
            int bit = player * AI_MASK_SHIFT + FIRST_BACK_ROW;
            int i;

            for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++, bit++) {
                if (mask & (1u << bit)) {
                    Ov002_RecordSelectedAction(player, i, 0, AI_TARGET_ACTION);
                    return;
                }
            }
            break;
        }
        }
        /* fall through: none found, pick as for the next group */
    case 0x1:
    case CRUSH_CARD_VIRUS:
    case MULTIPLY:
    case WOODLAND_SPRITE:
    case MULTIPLICATION_OF_ANTS:
    case 0x14c5:
    case BURST_BREATH:
    case 0x158c:
    case 0x164b:
    case 0x167d:
    case 0x169b:
    case ALTAR_FOR_TRIBUTE:
    case 0x1702:
    case ORCA_MEGA_FORTRESS_OF_DARKNESS:
    case DEDICATION_THROUGH_LIGHT_AND_DARKNESS:
    case ULTRA_EVOLUTION_PILL:
    case 0x1753:
    case 0x179b:
    case 0x17e1:
    case TRICKYS_MAGIC_4:
    case 0x1835:
    case 0x187e:
    case DECK_DEVASTATION_VIRUS:
    case GIFT_OF_THE_MARTYR:
    case 0x1941:
    case RAVIEL_LORD_OF_PHANTASMS:
    case 0x19b5:
    case 0x1a2b:
    case 0x1a2c:
    case 0x1a2d:
    case 0x1a2e:
    case DESTINY_HERO_DASHER:
    case SUPER_CONDUCTOR_TYRANNO:
    case BIG_EVOLUTION_PILL:
    case EDGE_HAMMER:
    case 0x1b1f:
        opponent = 1 - player;
        slot = Ov002_AiPickPriorityOrStrongSlot(opponent, mask, 0);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(opponent, slot, 0, AI_TARGET_ACTION);
            return;
        }
        slot = Ov002_AiPickExpendableSlot(player, mask, 0);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case 0x1147:
    case GREENKAPPA:
    case WIDESPREAD_RUIN:
    case FISSURE:
    case 0x1436:
    case JUDGMENT_OF_ANUBIS:
    case ROULETTE_BARREL:
    case SMASHING_GROUND:
    case DANGEROUS_MACHINE_TYPE_6:
    case ORDER_TO_CHARGE:
    case ORDER_TO_SMASH:
    case 0x17ea:
    case HAMMER_SHOT:
    case 0x1878:
    case D_D_TRAP_HOLE:
    case ICARUS_ATTACK:
        opponent = 1 - player;
        slot = Ov002_AiPickPriorityOrStrongSlot(opponent, mask, 1);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(opponent, slot, 0, AI_TARGET_ACTION);
            return;
        }
        slot = Ov002_AiPickWeakNonPrioritySlot(player, mask);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case FAIRYS_HAND_MIRROR:
    case 0x1623:
    case FIENDS_HAND_MIRROR:
    case 0x17ec:
    case TAIL_SWIPE:
        opponent = 1 - player;
        slot = Ov002_AiPickPriorityOrStrongSlot(opponent, mask, 0);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(opponent, slot, 0, AI_TARGET_ACTION);
            return;
        }
        slot = Ov002_AiPickWeakNonPrioritySlot(player, mask);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case CATAPULT_TURTLE:
    case RIRYOKU:
    case LAST_TURN:
        slot = Ov002_AiPickMaskedMonsterByStats(player, mask, 1, 0);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case SHIFT:
    case ANCIENT_LAMP:
    case 0x148a:
        opponent = 1 - player;
        slot = Ov002_AiPickMaskedMonsterByStats(opponent, mask, -1, -1);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(opponent, slot, 0, AI_TARGET_ACTION);
            return;
        }
        slot = Ov002_AiPickMaskedMonsterByStats(player, mask, 1, 1);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case LEVEL_UP:
        slot = Ov002_AiPickSlotByScore(player, mask, Ov002_AiFindLevelUpCard);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case 0x1a98:
        if (EFFECTS.effect->targets[2]) {
            Ov002_ClearSelectionAction();
            return;
        }
        slot = Ov002_AiPickSlotByScore(player, mask, Ov002_AiScoreCard6808Target);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case 0x1855:
    case SPIRITUAL_FIRE_ART_KURENAI:
    case ANCIENT_GEAR_EXPLOSIVE:
    case LINEAR_ACCELERATOR_CANNON:
        slot = Ov002_AiPickSlotByScore(player, mask, Ov002_AiScoreByBaseAttack);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    case NINJITSU_ART_OF_TRANSFORMATION:
    case SPIRITUAL_WATER_ART_AOI:
    case SPIRITUAL_WIND_ART_MIYABI:
    case 0x1a9a:
        slot = Ov002_AiPickSlotByScore(player, mask, Ov002_AiIsPreviousOpposingLinkTarget);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(player, slot, 0, AI_TARGET_ACTION);
            return;
        }
        break;
    }
    opponent = 1 - player;
    slot = Ov002_AiPickRandomSlot(opponent, mask);
    if (slot >= 0) {
        Ov002_RecordSelectedAction(opponent, slot, 0, AI_TARGET_ACTION);
        return;
    }
    slot = Ov002_AiPickRandomSlot(player, mask);
    if (slot >= 0) {
        Ov002_RecordSelectedAction(player, slot, 0, AI_TARGET_ACTION);
        return;
    }
}

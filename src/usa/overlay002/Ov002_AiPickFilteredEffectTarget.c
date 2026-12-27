#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "game/ov002_ai_cards.h"

typedef unsigned int u32;
typedef int (*Filter)(void *, int, int);
typedef struct { unsigned int id:13; unsigned int rest:19; } CardBits;
extern u32 Ov002_GetSlotMaskWhere(void *effect, Filter test);
extern unsigned int Card_GetLevel(int id);
extern int Card_IsFusion(int id);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern void Ov002_RecordSelectedAction(int player, int area, int index, int action);
extern void Ov002_ClearSelectionAction(void);
extern int func_ov002_0228ccb0(int player, u32 mask, int excludeConditional);
extern int func_ov002_0228cf9c(int player, u32 mask, int limitTo1400);
extern int Ov002_AiPickWeakNonPrioritySlot(int player, u32 mask);
extern int Ov002_AiPickMaskedMonsterByStats(int player, u32 mask, int attackOrder,
        int defenceOrder);
extern int Ov002_AiPickSlotByScore(int player, u32 mask, int (*scoreSlot)(int, int));
extern int Ov002_AiPickRandomSlot(int player, u32 mask);
extern int Ov002_AiFindLevelUpCard(int player, int slotIndex);
extern int Ov002_AiScoreCard6808Target(int player, int slotIndex);
extern int Ov002_AiScoreByBaseAttack(int player, int slotIndex);
extern int Ov002_AiIsPreviousOpposingLinkTarget(int player, int slotIndex);

void Ov002_AiPickFilteredEffectTarget(int player, int effectId, Filter filter) {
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
            int i;
            int shift;
            unsigned char *p = (unsigned char *)&DUEL + (player & 1) * sizeof(Ov002Player);
            shift = player << 4;
            CardBits *id = (CardBits *)(p + 0x30);
            i = 0;
            for (; i < 5; i++, shift++, p += sizeof(Ov002Slot), id =
                    (CardBits *)((unsigned char *)id + sizeof(Ov002Slot))) {
                if ((mask & (1u << shift)) && (((*(u32 *)(p + 0x40) >> 22) & 1) + ((*(u32 *)(p +
                        0x40) >> 23) & 1)) && (int)Card_GetLevel(id->id) <= 4) {
                    Ov002_RecordSelectedAction(player, i, 0, AI_TARGET_ACTION);
                    return;
                }
            }
            break;
        }
        case INSECT_IMITATION: {
            int shift = player << 4;
            int i = 0;
            for (; i < 5; i++, shift++) {
                if ((mask & (1u << shift)) && Ov002_CountListableCards(player, effectId,
                        Ov002_GetSlotLevel(player, i))) {
                    Ov002_RecordSelectedAction(player, i, 0, AI_TARGET_ACTION);
                    return;
                }
            }
            break;
        }
        case METAMORPHOSIS: {
            unsigned char *p = (unsigned char *)&DUEL + (player & 1) * sizeof(Ov002Player);
            int shift = player << 4;
            CardBits *id = (CardBits *)(p + 0x30);
            int i = 0;
            for (; i < 5; i++, shift++, id = (CardBits *)((unsigned char *)id +
                    sizeof(Ov002Slot))) {
                if ((mask & (1u << shift)) && Card_IsFusion(id->id) == 0) {
                    Ov002_RecordSelectedAction(player, i, 0, AI_TARGET_ACTION);
                    return;
                }
            }
            break;
        }
        case ELEMENTAL_HERO_TEMPEST: {
            int shift = (player << 4) + 5;
            int i = 5;
            for (; i < 10; i++, shift++) {
                if (mask & (1u << shift)) {
                    Ov002_RecordSelectedAction(player, i, 0, AI_TARGET_ACTION);
                    return;
                }
            }
            break;
        }
        }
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
        slot = func_ov002_0228ccb0(opponent, mask, 0);
        if (slot >= 0) {
            Ov002_RecordSelectedAction(opponent, slot, 0, AI_TARGET_ACTION);
            return;
        }
        slot = func_ov002_0228cf9c(player, mask, 0);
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
        slot = func_ov002_0228ccb0(opponent, mask, 1);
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
        slot = func_ov002_0228ccb0(opponent, mask, 0);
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

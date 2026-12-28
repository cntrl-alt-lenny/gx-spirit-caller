#include "game/card_ids.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_field.h"

extern char gOv002_Duel_BattlePosition[], gOv002_Duel_SlotCounter[];
extern unsigned int Card_GetType(int id), Card_GetAttribute(int id);
extern int Card_IsToon(int id), Card_IsArchfiend(int id), Card_IsAmazoness(int id),
        Card_IsThreePartMonsterGroup(int card), Card_IsHarpie(int id), Card_IsInSet1AD6_1AD7_1AD8(int card);
extern int Ov002_GetSlotCardId(int player, int slot),
        Ov002_GetSpellImmunityMask(int player, int slot),
        Ov002_GetTrapImmunityMask(int player, int slot);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId),
        Ov002_GetSlotEffectValue(int player, int slot, int effectId),
        Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value),
        Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_CountEffectiveSlotLinksById(int player, int slot, int sourceId),
        Ov002_CountEnabledSlotLinksById(int player, int slot, int sourceId);
extern int Ov002_CountFaceUpMonstersLinkedToId(int player, int sourceId),
        Ov002_CountEffectiveLinksFromPlayer(int player, int slot, int sourceId, int sourcePlayer),
        Ov002_IsNormalMonsterInSlot(int, int);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CountFaceUpMonstersOfTypeExcept(int, int, int),
        Ov002_CountFaceUpMonstersOfAttributeExcept(int, int, int),
        Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountEnabledLinksFromPlayer(
        int player, int slot, int sourceId, int sourcePlayer),
        Ov002_GetSlotAttack(int, int), Ov002_HasFaceUpToon(int player),
        Ov002_CountMonsters(int), Ov002_IsFieldSpell(int);
extern int Ov002_CountMonstersByFaceAndPosition(int player, u16 faceUp, u16 battlePosition);

#define WORD(p) (*(u32 *)(p))
#define HALF(p) (*(u16 *)(p))

/* Whether the monster in (player, slot) may attack the one in (targetPlayer, targetSlot), going by
 * the effects in play. checkRestrictions adds the rules on which monster may be chosen. */
int Ov002_CanAttackMonster(
        int player, int slot, int targetPlayer, int targetSlot, int checkRestrictions) {
    int cardId, targetId, spellImmunity, trapImmunity, offset, slotOffset, targetOffset,
            targetSlotOffset, trapImmune, spellImmune;
    int i, count;
    char *entry, *otherEntry;
    int j;
    char *normalEntry, *normalRow, *targetRow, *faces, *targetFaces;
    int k, l;
    cardId = Ov002_GetSlotCardId(player, slot);
    targetId = Ov002_GetSlotCardId(targetPlayer, targetSlot);
    spellImmunity = Ov002_GetSpellImmunityMask(player, slot);
    trapImmunity = Ov002_GetTrapImmunityMask(player, slot);
    if (targetId == 0)
        return 0;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION)) {
        if (!Ov002_GetSlotEffectValue(1 - player, PLAYER_EFFECTS, DIFFUSION_WAVE_MOTION))
            return 0;
        if (Ov002_SlotHasEffectValue(targetPlayer, targetSlot, DIFFUSION_WAVE_MOTION, 0))
            return 0;
    }
    slotOffset = SLOT_OFFSET(slot);
    offset = PLAYER_OFFSET(player);
    faces = gOv002_Duel_SlotActive + offset;
    if (EFFECT_ACTIVE(HALF(faces + slotOffset),
                WORD(gOv002_Duel_SlotFlags + offset + slotOffset))) {
        switch (cardId) {
        case 0x14fe:
            return 0;
        case ASURA_PRIEST:
        case 0x1644:
        case ELEMENTAL_HERO_WILDEDGE:
            if (!Ov002_GetSlotEffectValue(player, slot, ASURA_PRIEST))
                return 0;
            if (Ov002_GetSlotLinkKind(targetPlayer, targetSlot, player, slot))
                return 0;
            break;
        case CHIMERATECH_OVERDRAGON:
            if (!Ov002_GetSlotEffectValue(player, slot, ASURA_PRIEST))
                return 0;
            break;
        case ULTIMATE_TYRANNO:
            if (WORD(gOv002_Duel_SlotCounter + offset + slotOffset)) {
                if (!Ov002_GetSlotEffectValue(player, slot, ASURA_PRIEST))
                    return 0;
                if (Ov002_GetSlotLinkKind(targetPlayer, targetSlot, player, slot))
                    return 0;
            }
            break;
        }
    }
    if (Ov002_CountEffectiveSlotLinksById(player, slot, TOON_DEFENSE))
        return 0;
    if (Ov002_CountEffectiveSlotLinksById(player, slot, ASTRAL_BARRIER))
        return 0;
    if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, STAUNCH_DEFENDER))
        return Ov002_SlotHasEffect(targetPlayer, targetSlot, STAUNCH_DEFENDER);
    spellImmune = spellImmunity & 2;
    if (spellImmune <= 0 &&
            Ov002_CountFaceUpMonstersLinkedToId(targetPlayer, RING_OF_MAGNETISM) > 0)
        return Ov002_CountEnabledSlotLinksById(targetPlayer, targetSlot, RING_OF_MAGNETISM);
    trapImmune = trapImmunity & 2;
    if (trapImmune <= 0) {
        count = 0;
        entry = (char *)&DUEL + PLAYER_OFFSET(targetPlayer) + 0x30;
        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            if (((Ov002CardWord *)entry)->id && Ov002_SlotHasEffect(targetPlayer, i, TAUNT)) {
                if (i == targetSlot) {
                    count = 0;
                    break;
                }
                count++;
            }
            entry += sizeof(Ov002Slot);
        }
        if (count)
            return 0;
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x17fd))
            return 0;
    }
    targetOffset = PLAYER_OFFSET(targetPlayer);
    targetRow = (char *)&DUEL + targetOffset;
    {
        otherEntry = targetRow + 0x30;
        for (j = 0; j <= LAST_MONSTER_SLOT; j++) {
            if (j != targetSlot && ((Ov002CardWord *)otherEntry)->id &&
                    Ov002_CountEffectiveLinksFromPlayer(targetPlayer, j, 0x15ea, targetPlayer))
                return 0;
            otherEntry += sizeof(Ov002Slot);
        }
    }
    targetSlotOffset = SLOT_OFFSET(targetSlot);
    targetFaces = gOv002_Duel_SlotActive + targetOffset;
    if (EFFECT_ACTIVE(HALF(targetFaces + targetSlotOffset),
                WORD(gOv002_Duel_SlotFlags + targetOffset + targetSlotOffset))) {
        switch (targetId) {
        case 0x1753:
            if (Ov002_CountFaceUpMonstersOfType(targetPlayer, 13))
                return 0;
            break;
        case 0x1744:
        case 0x1755:
        case 0x1756:
        case 0x1863:
            if (Ov002_CountFaceUpMonstersOfTypeExcept(
                        targetPlayer, Card_GetType(targetId), targetSlot))
                return 0;
            break;
        case 0x179d: {
            normalRow = (char *)((u32)&DUEL + targetOffset);
            normalEntry = normalRow + 0x30;
            for (k = 0; k <= LAST_MONSTER_SLOT; k++) {
                if (((Ov002CardWord *)normalEntry)->id && HALF(normalRow + 0x38) &&
                        Ov002_IsNormalMonsterInSlot(targetPlayer, k) &&
                        Ov002_GetSlotLevel(targetPlayer, k) <= 3)
                    return 0;
                normalEntry += sizeof(Ov002Slot);
                normalRow += sizeof(Ov002Slot);
            }
            break;
        }
        case 0x1b7e:
            if (Ov002_CountFaceUpMonstersOfAttributeExcept(
                        targetPlayer, Card_GetAttribute(targetId), targetSlot))
                return 0;
            break;
        }
    }
    if (HALF(targetFaces + targetSlotOffset)) {
        if (Ov002_GetSlotType(targetPlayer, targetSlot) == 10 &&
                Ov002_CountActiveCardsOf(targetPlayer, 0x1703, -1))
            return 0;
        if (Card_IsAmazoness(targetId) && targetId != AMAZONESS_TIGER &&
                Ov002_CountActiveCardsOf(targetPlayer, AMAZONESS_TIGER, -1))
            return 0;
        if (Card_IsArchfiend(targetId) && targetId != 0x168c &&
                Ov002_CountActiveCardsOf(targetPlayer, 0x168c, -1))
            return 0;
        if (Card_IsThreePartMonsterGroup(targetId) && targetId != 0x18a0 &&
                Ov002_CountActiveCardsOf(targetPlayer, 0x18a0, -1))
            return 0;
        if (Ov002_CountEnabledLinksFromPlayer(
                    targetPlayer, targetSlot, HERO_RING, 1 - player) &&
                trapImmune <= 0 && Ov002_GetSlotAttack(player, slot) >= 1900)
            return 0;
        if (Card_IsInSet1AD6_1AD7_1AD8(targetId) && Ov002_CountActiveCardsOf(targetPlayer, 0x1aeb, -1))
            return 0;
    }
    if (checkRestrictions) {
        if (EFFECT_ACTIVE(HALF(faces + slotOffset),
                    WORD(gOv002_Duel_SlotFlags + offset + slotOffset))) {
            switch (cardId) {
            case MANGA_RYU_RAN:
            case TOON_MERMAID:
            case TOON_SUMMONED_SKULL:
            case BLUE_EYES_TOON_DRAGON:
            case 0x154a:
                if (Ov002_HasFaceUpToon(targetPlayer)) {
                    if (!HALF(targetFaces + targetSlotOffset) ||
                            !Card_IsToon(((Ov002CardWord *)
                                    (targetRow + targetSlotOffset + 0x30))->id))
                        return 0;
                }
                break;
            }
        }
        if (EFFECT_ACTIVE(HALF(targetFaces + targetSlotOffset),
                    WORD(gOv002_Duel_SlotFlags + targetOffset + targetSlotOffset))) {
            switch (targetId) {
            case 0x1399:
                if (Ov002_CountMonsters(targetPlayer) > 1)
                    return 0;
                break;
            case 0x13cd:
                if (Ov002_IsFieldSpell(UMI))
                    return 0;
                break;
            case 0x164e:
                return 0;
            case 0x18b6:
                if (Ov002_CountMonstersByFaceAndPosition(targetPlayer, 0, 1))
                    return 0;
                break;
            }
        }
        if (HALF(targetFaces + targetSlotOffset)) {
            switch (Ov002_GetSlotType(targetPlayer, targetSlot)) {
            case 18:
                if (Ov002_CountActiveCardsOf(targetPlayer, 0x16ed, targetSlot))
                    return 0;
                break;
            case 15:
                if (Ov002_CountActiveCardsOf(targetPlayer, MARAUDING_CAPTAIN, targetSlot))
                    return 0;
                break;
            case 19:
                if (targetId != BATTERYMAN_D &&
                        Ov002_CountActiveCardsOf(targetPlayer, BATTERYMAN_D, targetSlot))
                    return 0;
                break;
            }
            if (targetId != 0x1a1e && Card_IsHarpie(targetId) &&
                    Ov002_CountActiveCardsOf(targetPlayer, 0x1a1e, targetSlot))
                return 0;
            if (targetId != 0x1a56 && Ov002_CountActiveCardsOf(targetPlayer, 0x1a56, targetSlot))
                return 0;
        }
        if (spellImmune <= 0 && Ov002_CountActiveCardsOf(targetPlayer, 0x1777, -1) &&
                Ov002_CountFaceUpCardsOf(targetPlayer, MARSHMALLON)) {
            if (!HALF(targetFaces + targetSlotOffset))
                return 0;
            if (targetId != MARSHMALLON)
                return 0;
        }
        if (Ov002_CountActiveCardsOf(targetPlayer, 0x18b1, -1) &&
                !HALF(targetFaces + targetSlotOffset) &&
                HALF(gOv002_Duel_BattlePosition + targetOffset + targetSlotOffset))
            return 0;
        {
            for (l = 0; l < MONSTER_SLOTS; l++) {
                if (l != targetSlot &&
                        Ov002_GetSlotCardId(targetPlayer, l) == HAMON_LORD_OF_STRIKING_THUNDER) {
                    u32 flags = WORD(targetRow + 0x40);
                    if (EFFECT_ACTIVE(HALF(targetRow + 0x38), flags) && HALF(targetRow + 0x36))
                        return 0;
                }
                targetRow += sizeof(Ov002Slot);
            }
        }
        if (trapImmune <= 0 && Ov002_SlotHasEffect(player, PLAYER_EFFECTS, A_FEINT_PLAN) &&
                !HALF(targetFaces + targetSlotOffset))
            return 0;
    }
    return 1;
}

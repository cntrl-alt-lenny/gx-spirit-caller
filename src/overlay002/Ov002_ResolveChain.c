#include "game/ov002_card_copies.h"
#include "game/ov002_player_fields.h"
#include "game/ov002_slot_rows.h"
#include "game/ov002_effect_steps.h"
#include "game/ov002_chain.h"
#include "game/ov002_turn.h"
#include "game/ov002_battle.h"
#include "game/card_text.h"
#include "game/ov002_card_search.h"
#include "game/ov002_counters.h"
#include "game/ov002_display_commands.h"
#include "game/ov002_duel_link.h"
#include "game/ov002_effects.h"
#include "game/ov002_events.h"
#include "game/ov002_field_counts.h"
#include "game/ov002_leave_field.h"
#include "game/ov002_queue.h"
#include "game/ov002_recheck.h"
#include "game/ov002_request.h"
#include "game/ov002_slot_effects.h"

#define PLAYER_BYTES(p) ((char *)&DUEL + ((p) & 1) * (int)sizeof(Ov002Player))
#define LIVE_CARD(p, s) (&((Ov002Slot *)(PLAYER_BYTES(p) + 0x30))[s].card)
#define HAND_CARD(p, i) (&DUEL.players[(p) & 1].hand[i])
#define NEGATE(link) \
    ((link)->effectNegated = 1, Ov002_DisableSlotCopyAndShowNegation((link)->player, (link)->slot, (link)->copy))

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsArchfiend(int id);
extern int Card_GetSpellCounterLimit(int card);
extern void Ov002_QueueAddSlotEffect(
        int player, int slot, unsigned short effectKey, int kindAndParameter, unsigned short value);

/* Resolves the chain from the newest link down, one step of EFFECTS.resolveState per call.
 * 0: wait, and mark the cards that look for a chain of three or more. 1-2: show the link.
 * 3: is its card negated? 4: cards that negate what targets them. 5: start to resolve.
 * 6: Ov002_ResolveEffect until it returns 0. 7: cards that react to the resolved link.
 * 100-101: recheck the field, then the next link. 102-103: after the last link, send the used
 * cards to the Graveyard and take the marks of this chain away. */
int Ov002_ResolveChain(void) {
    int current = EFFECTS.count - 1;
    Ov002Effect *link = &LINKS[current];
    Ov002Effect *previous;
    int i, targetIndex, side, index, id, location;

    if (EFFECTS.count > 1) {
        previous = link - 1;
    } else {
        previous = 0;
    }
    switch (EFFECTS.resolveState) {
    case 0: {
        int player, slot, cardId;
        EFFECTS.eventCount = 0;
        EFFECTS.awaitingReply = 0;
        if (EFFECTS.count < 2) {
            EFFECTS.resolveState += 2;
            return 1;
        }
        Ov002_QueueWait(0x1e);
        if (EFFECTS.count >= 3) {
            for (player = 0; player < 2; player++) {
                for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                    if (SLOT(player, slot).card.id && SLOT(player, slot).faceUp &&
                            !SLOT_PENDING(SLOT(player, slot).flags)) {
                        cardId = Ov002_GetSlotCardId(player, slot);
                        switch (cardId) {
                        case 0x1ae9:
                        case 0x1aea:
                            if (!Ov002_SlotHasEffect(player, slot, EFFECT_KEY_CHAIN_LENGTH)) {
                                Ov002_QueueAddSlotEffect(
                                        player, slot, EFFECT_KEY_CHAIN_LENGTH, EFFECT_ONLY_FACE, 0);
                            }
                            break;
                        }
                    }
                }
            }
        }
        EFFECTS.resolveState++;
        return 1;
    }
    case 1: {
        u32 linkSlot = gOv002_Chain_LinkLocations[(u32)current].slot;
        u32 linkPlayer = gOv002_Chain_LinkLocations[(u32)current].player;
        Ov002_QueueCommand(
                (u16)((linkPlayer ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_RESOLVING_LINK),
                (u16)linkSlot, (u16)(current + 1), 0);
        EFFECTS.resolveState++;
        return 1;
    }
    case 2:
        if (TURN.linked) {
            Ov002_SendShortLinkMessage(LINK_CURRENT_INDEX, (u16)current, 0, 0);
        }
        EFFECTS.current = EFFECTS.count - 1;
        EFFECTS.resolveState++;
        /* fall through */
    case 3:
        if (!link->effectNegated && Ov002_IsCardEffectNegated(link)) {
            NEGATE(link);
        }
        EFFECTS.resolveState++;
        EFFECTS.targetIndex = 0;
        EFFECTS.dieAttempt = 0;
        REQUEST.reply[0] = 0;
        for (i = 0; i < link->targetCount; i++) {
            Ov002_RefreshMovedTargetSlot(link, i);
        }
        return 1;
    case 4:
        /* Revisit each target. A die roll can suspend the check on the same target. */
        if (link->activationNegated || link->effectNegated) {
            if (link->category == 2 || link->copy != COPY(SLOT(link->player, link->slot).card)) {
                EFFECTS.resolveState++;
                return 1;
            }
        }
        while (EFFECTS.targetIndex < link->targetCount) {
            location = Ov002_GetTargetSlot(link,EFFECTS.targetIndex);
            side = (u8)location;
            index = (u8)((u16)location >> 8);
            targetIndex = EFFECTS.targetIndex;
            if (index <= LAST_MONSTER_SLOT &&
                    Ov002_IsTargetStillThere(link, targetIndex, &location)) {
                id = Ov002_GetSlotCardId(side, index);
                if (Ov002_EffectStillFitsSlot(link, side, index)) {
                    if (EFFECTS.dieAttempt == 0) {
                        /* Several negations below report the Rod of Silence ID on destruction. */
                        if (Card_GetType(link->id) == CARD_TYPE_SPELL &&
                                Ov002_CountEnabledSlotLinksById(
                                        side, index, ROD_OF_SILENCE_KAY_EST)) {
                            /* The source comes back as player | slot << 8. */
                            int source = Ov002_FindLinkSourceById(
                                    side, index, ROD_OF_SILENCE_KAY_EST, 1);
                            int sourceSlot = ((u16)source >> 8) & 0xff;
                            Ov002_QueueCardActivation((u8)source, (u8)sourceSlot,
                                    COPY(SLOT((u8)source, (u8)sourceSlot).card));
                            NEGATE(link);
                            if (link->slot <= FIELD_SLOT) {
                                Ov002_DestroySlotBySourceId(link->player, link->slot,
                                        link->player != side, ROD_OF_SILENCE_KAY_EST);
                            }
                            EFFECTS.resolveState++;
                            return 1;
                        }
                        if (Card_GetType(link->id) == CARD_TYPE_SPELL &&
                                SLOT(side, index).faceUp &&
                                Ov002_GetSlotType(side, index) == 15 &&
                                Ov002_CountActiveCardsOf(side, 0x14ca, -1)) {
                            Ov002_QueueShowActiveCardEffects(side, 0x14ca);
                            NEGATE(link);
                            if (link->slot <= FIELD_SLOT) {
                                Ov002_DestroySlotBySourceId(link->player, link->slot,
                                        link->player != side, ROD_OF_SILENCE_KAY_EST);
                            }
                            EFFECTS.resolveState++;
                            return 1;
                        }
                        if (!Card_IsMonster(link->id) && link->targetCount == 1 &&
                                SLOT(side, index).faceUp && Ov002_GetSlotType(side, index) == 7 &&
                                Ov002_CountActiveAttackMonstersWithBattle(side, 0x1a07) &&
                                !link->effectNegated) {
                            NEGATE(link);
                        }
                        if (Card_GetType(link->id) == CARD_TYPE_SPELL) {
                            int source = Ov002_FindActiveLinkSourceByFlag5(
                                    side, index, RARE_METALMORPH, 0);
                            if (source != NO_LINK) {
                                int sourceSlot = (u8)((u16)source >> 8);
                                Ov002_QueueCardActivation((u8)source, sourceSlot,
                                        COPY(SLOT((u8)source, sourceSlot).card));
                                NEGATE(link);
                                if (link->slot <= FIELD_SLOT) {
                                    Ov002_QueueAddSlotEffect(link->player, link->slot,
                                            EFFECT_KEY_NEGATED_BACK_ROW, EFFECT_FOREVER, 0);
                                }
                                Ov002_QueueSetSlotFlag(
                                        (u8)source, sourceSlot, SLOT_EFFECT_MARK_BIT, 1);
                            }
                        }
                        switch (id) {
                        case BIG_SHIELD_GARDNA:
                        case 0x18bd: {
                            if (Card_GetType(link->id) != CARD_TYPE_SPELL ||
                                    link->targetCount != 1) {
                                break;
                            }
                            if (!SLOT(side, index).faceUp &&
                                    !Ov002_IsSlotProhibited(side, index)) {
                                if (!SLOT(side, index).battlePosition ||
                                        !Ov002_SlotHasEffect(0, PLAYER_EFFECTS, GORGON_S_EYE)) {
                                    if (!gOv002_Duel_BattlePosition[side & 1]
                                                    .slots[index]
                                                    .battlePosition) {
                                        Ov002_QueueChangePosition(side, index, 0, 0, id, 0);
                                    }
                                    Ov002_QueueFlipCard(side, index, 0, 0, 0);
                                    link->sendToGrave = link->effectNegated =
                                            link->activationNegated = 1;
                                    Ov002_QueueCardActivation(
                                            side, index, COPY(SLOT(side, index).card));
                                    Ov002_DisableSlotCopyAndShowNegation(link->player, link->slot,
                                            link->copy);
                                    EFFECTS.resolveState++;
                                    return 1;
                                }
                            }
                            break;
                        }
                        case 0x14c4:
                        case 0x14c7:
                            if (Card_GetType(link->id) == CARD_TYPE_SPELL &&
                                    SLOT_EFFECT_ACTIVE(side, index)) {
                                Ov002_QueueCardActivation(
                                        side, index, COPY(SLOT(side, index).card));
                                NEGATE(link);
                                if (link->slot <= FIELD_SLOT) {
                                    Ov002_DestroySlotBySourceId(link->player, link->slot,
                                            link->player != side, ROD_OF_SILENCE_KAY_EST);
                                }
                                EFFECTS.resolveState++;
                                return 1;
                            }
                            break;
                        case TYRANT_DRAGON:
                        case FIEND_SKULL_DRAGON:
                        case ANCIENT_GEAR_ENGINEER:
                            if (Card_GetType(link->id) == CARD_TYPE_TRAP &&
                                    SLOT_EFFECT_ACTIVE(side, index)) {
                                Ov002_QueueCardActivation(
                                        side, index, COPY(SLOT(side, index).card));
                                NEGATE(link);
                                if (link->slot <= FIELD_SLOT) {
                                    Ov002_DestroySlotBySourceId(link->player, link->slot,
                                            link->player != side, ROD_OF_SILENCE_KAY_EST);
                                }
                                EFFECTS.resolveState++;
                                return 1;
                            }
                            break;
                        case 0x1529:
                            if (!Ov002_GetSlotCounterBelowLimit(side, index)) {
                                break;
                            }
                        case 0x1534:
                            if (!Card_IsMonster(link->id) && link->category == 0 &&
                                    SLOT_EFFECT_ACTIVE(side, index)) {
                                Ov002Effect response = {0};
                                response.id = id;
                                response.category = 1;
                                response.copy = (u16)COPY(SLOT(side, index).card);
                                response.player = (u16)side;
                                response.slot = (u16)index;
                                Ov002_QueueCardActivation(
                                        side, index, COPY(SLOT(side, index).card));
                                link->sendToGrave = link->effectNegated = link->activationNegated =
                                        1;
                                Ov002_DisableSlotCopyAndShowNegation(link->player, link->slot,
                                        link->copy);
                                Ov002_DestroyNegatedSlot(&response, link->player, link->slot);
                                EFFECTS.resolveState++;
                                return 1;
                            }
                            break;
                        case 0x1614:
                            if (Card_IsMonster(link->id) && link->targetCount == 1 &&
                                    (link->slot <= LAST_MONSTER_SLOT || link->slot > FIELD_SLOT) &&
                                    SLOT_EFFECT_ACTIVE(side, index) && !link->effectNegated) {
                                Ov002_QueueCardActivation(
                                        side, index, COPY(SLOT(side, index).card));
                                NEGATE(link);
                            }
                            break;
                        case 0x172e:
                            if (link->player != side) {
                                if (!Card_IsMonster(link->id) ||
                                        (link->slot >= FIRST_BACK_ROW && link->slot < FIELD_SLOT)) {
                                    if (SLOT_EFFECT_ACTIVE(side, index) && !link->effectNegated) {
                                        Ov002_QueueCardActivation(
                                                side, index, COPY(SLOT(side, index).card));
                                        NEGATE(link);
                                    }
                                }
                            }
                            break;
                        case SILENT_SWORDSMAN_LV3:
                            if (link->player != side && Card_GetType(link->id) == CARD_TYPE_SPELL &&
                                    SLOT_EFFECT_ACTIVE(side, index) && !link->effectNegated) {
                                Ov002_QueueCardActivation(
                                        side, index, COPY(SLOT(side, index).card));
                                NEGATE(link);
                            }
                            break;
                        case 0x1a1d:
                            if (link->targetCount == 1 &&
                                    (!Card_IsMonster(link->id) ||
                                            (link->slot >= FIRST_BACK_ROW &&
                                                    link->slot < FIELD_SLOT)) &&
                                    SLOT(side, index).counter == BATTERYMAN_D &&
                                    SLOT_EFFECT_ACTIVE(side, index) && !link->effectNegated) {
                                Ov002_QueueCardActivation(
                                        side, index, COPY(SLOT(side, index).card));
                                NEGATE(link);
                            }
                            break;
                        case 0x168c:
                        case 0x168d:
                        case 0x168f:
                        case 0x1690:
                        case 0x1691:
                        case SKULL_ARCHFIEND_OF_LIGHTNING:
                            if (SLOT_EFFECT_ACTIVE(side, index) && link->player != side) {
                                if (REQUEST.reply[0] == 0) {
                                    Ov002_QueueCardActivation(
                                            side, index, COPY(SLOT(side, index).card));
                                    Ov002_RequestDieRoll(side, index);
                                    return 1;
                                }
                                if (Ov002_MatchesArchfiendDieRoll(
                                            id, REQUEST.reply[0])) {
                                    NEGATE(link);
                                    if (link->slot <= FIELD_SLOT) {
                                        Ov002_DestroySlotBySourceId(
                                                link->player, link->slot, link->player != side, id);
                                    }
                                    EFFECTS.resolveState++;
                                    return 1;
                                }
                                REQUEST.reply[0] = 0;
                            }
                            break;
                        }
                        if (link->player != side && Card_IsArchfiend(id) &&
                                SLOT(side, index).faceUp &&
                                Ov002_CountActiveCardsOf(side, 0x168e, -1)) {
                            Ov002_QueueShowCardEffect(side, id);
                            EFFECTS.dieAttempt++;
                            return 1;
                        }
                    } else {
                        if (EFFECTS.dieAttempt <= Ov002_CountActiveCardsOf(side, 0x168e, -1)) {
                            if (!REQUEST.reply[0]) {
                                Ov002_RequestDieRoll(side, index);
                                return 1;
                            }
                            if (Ov002_MatchesArchfiendDieRoll(
                                        0x168e, REQUEST.reply[0])) {
                                NEGATE(link);
                                if (link->slot <= FIELD_SLOT) {
                                    Ov002_DestroySlotBySourceId(
                                            link->player, link->slot, link->player != side, id);
                                }
                                EFFECTS.resolveState++;
                                return 1;
                            }
                            REQUEST.reply[0] = 0;
                            EFFECTS.dieAttempt++;
                            return 1;
                        }
                    }
                }
            } else if (index == GRAVE && !link->effectNegated && Ov002_CountActiveCards(0x17b9)) {
                Ov002_QueueShowActiveCardEffects(-1, 0x17b9);
                NEGATE(link);
            }
            EFFECTS.targetIndex++;
            EFFECTS.dieAttempt = 0;
        }
        EFFECTS.resolveState++;
        return 1;
    case 5:
        EFFECTS.effect = link;
        EFFECTS.resolveResult = RESOLVE_BEGIN;
        EFFECTS.targetIndex = 0;
        EFFECTS.dieAttempt = 0;
        if (Ov002_IsRemoteEffect(link)) {
            Ov002_SendLinkMessage(LINK_RESOLVE, EFFECTS.count - 1, link, sizeof(Ov002Effect));
        } else {
            if (!link->activationNegated) {
                if (!Card_IsMonster(link->id) &&
                        DUEL_INFO.localPlayer == (link->player ^ link->swapPlayer)) {
                    /* Ov002CardRecord.known: the local player has seen this copy. */
                    gOv002_DuelCardRecords[link->copy].idFlags |= 0x8000;
                }
                Ov002_RecordSpellTrapActivation(link, EFFECTS.count - 1);
            }
            if (!Ov002_CanResolveLink(link)) {
                EFFECTS.resolveResult = 0;
                EFFECTS.resolveState = 7;
                return 1;
            }
        }
        EFFECTS.resolveState++;
        return 1;
    case 6:
        if (!Ov002_IsRemoteEffect(link)) {
            EFFECTS.resolveResult = Ov002_ResolveEffect(link, previous);
        }
        if (!EFFECTS.resolveResult) {
            EFFECTS.resolveState++;
        }
        return 1;
    case 7: {
        /* The original reads the copy and face through different base addresses. */
        int n;
        if (link->slot <= FIELD_SLOT &&
                COPY_AT(LIVE_CARD(link->player, link->slot)) == link->copy &&
                ((Ov002SlotFace *)(gOv002_Duel_SlotActive + PLAYER_OFFSET(link->player)))[link->slot]
                        .faceUp &&
                Ov002_ShouldSendToGraveAfterChain(link)) {
            Ov002_QueueSetSlotFlag(
                    link->player, link->slot, SLOT_SEND_TO_GRAVE_AFTER_CHAIN_BIT, 1);
        }
        if (!link->activationNegated && !link->category) {
            for (int pass = 0; pass < 2; pass++) {
                int player, i, id;
                player = TURN.turnPlayer ^ pass;
                for (i = 0; i <= FIELD_SLOT; i++) {
                    id = Ov002_GetSlotCardId(player, i);
                    if (!id || !SLOT_EFFECT_ACTIVE(player, i) ||
                            !Ov002_SlotHasEffectValue(
                                    player, i, EFFECT_KEY_ACTIVATION, link->copy)) {
                        continue;
                    }
                    if (Card_IsMonster(id)) {
                        if (i < MONSTER_SLOTS) { /* monster slot */
                        } else {
                            continue;
                        }
                    } else {
                        if (i <= LAST_MONSTER_SLOT) {
                            continue;
                        }
                    }
                    switch (id) {
                    case SPELL_ABSORPTION:
                        Ov002_QueueCardActivation(player, i, COPY(SLOT(player, i).card));
                        Ov002_QueueGainLifePoints(player, 500);
                        break;
                    case 0x1520:
                        Ov002_QueueCardActivation(player, i, COPY(SLOT(player, i).card));
                        Ov002_QueueAddSlotEffect(player, i, (u16)id, EFFECT_ONLY_FACE_TURN, 200);
                        break;
                    case CHAIN_BURST:
                    case CURSE_OF_DARKNESS:
                        Ov002_QueueCardActivation(player, i, COPY(SLOT(player, i).card));
                        Ov002_QueueLoseLifePointsByEffect(
                                link->player, 1000, link->player != player, id);
                        break;
                    case 0x1964:
                        if (player == link->player) {
                            Ov002_QueueCardActivation(player, i, COPY(SLOT(player, i).card));
                            Ov002_QueueLoseLifePointsByEffect(1 - player, 400, 1, id);
                        }
                        break;
                    case 0x1982:
                        Ov002_QueueCardActivation(player, i, COPY(SLOT(player, i).card));
                        Ov002_QueueLoseLifePointsByEffect(1 - player, 1000, 1, id);
                        break;
                    case 0x16bb:
                        /* An on-field trigger; swapPlayer when the link is the other side's. */
                        Ov002_TryTriggerEffect(
                                (((u32)player << 31) & 0x80000000) |
                                        (((player != link->player) << 24) & 0x1000000) | 0x200000 |
                                        (((u32)i << 16) & 0x1f0000) | (u16)id,
                                (u16)COPY(SLOT(player, i).card), 0);
                        break;
                    case 0x1a22:
                    case 0x1a26:
                    case 0x1a37:
                        Ov002_TryTriggerEffect(
                                SLOT_TRIGGER(player, i, id), (u16)COPY(SLOT(player, i).card), 0);
                        break;
                    default:
                        n = Ov002_GetSlotSpellCounterCount(player, i);
                        if (n < Card_GetSpellCounterLimit(id)) {
                            Ov002_QueueChangeCappedCounters(player, i, 1);
                            if (Ov002_GetSlotCardId(player, i) == TOWER_OF_BABEL &&
                                    Ov002_GetSlotSpellCounterCount(player, i) + 1 == 4) {
                                Ov002_QueueAddSlotEffect(
                                        player, i, TOWER_OF_BABEL, EFFECT_ONLY_FACE, link->player);
                            }
                        }
                        break;
                    }
                }
            }
        }
        if (!link->activationNegated && (!link->modifiedByReply || link[1].id != DARK_DEAL) &&
                link->targetCount) {
            for (int pass = 0; pass < 2; pass++) {
                int player, i, id;
                player = TURN.turnPlayer ^ pass;
                for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                    if (SLOT(player, i).card.id && SLOT_EFFECT_ACTIVE(player, i) &&
                            Ov002_SlotHasEffectValue(player, i, EFFECT_KEY_TARGETED, link->copy)) {
                        Ov002_QueueAddSlotEffect(player, i, 0x1598, EFFECT_ONLY_FACE_TURN, 0);
                    }
                }
            }
        }
        if (!link->activationNegated && link->slot <= FIELD_SLOT && !link->category &&
                Ov002_SlotHasEffectValue(link->player, PLAYER_EFFECTS, GRAVEROBBER, link->copy)) {
            Ov002_QueueShowCardEffect(link->player, GRAVEROBBER);
            Ov002_QueueLoseLifePointsByEffect(link->player, 2000, 0, GRAVEROBBER);
        }
        Ov002_ApplyRoyalWritOfTaxation(link->id);
        if (Card_GetIcon(link->id) == 1 && previous && previous->player != link->player &&
                previous->activationNegated && !(TURN.flags & 1) &&
                Ov002_CountInHand(link->player, 0x190a)) {
            Ov002_TryTriggerEffect((((u32)link->player << 31) & 0x80000000) |
                            (OFF_FIELD_TRIGGER_BITS(0, NO_EFFECT_SLOT) | 0x190a),
                    (u16)COPY_AT(
                            HAND_CARD(link->player, Ov002_FindInHandByName(link->player, 0x190a))),
                    previous->id);
        }
        if (Card_GetIcon(link->id) == 1 && !link->activationNegated && !(TURN.flags & 1) &&
                Ov002_CountInHand(link->player, 0x1a28)) {
            Ov002_TryTriggerEffect((((u32)link->player << 31) & 0x80000000) |
                            (OFF_FIELD_TRIGGER_BITS(0, NO_EFFECT_SLOT) | 0x1a28),
                    (u16)COPY_AT(
                            HAND_CARD(link->player, Ov002_FindInHandByName(link->player, 0x1a28))),
                    0);
        }
        if (link->activationNegated) {
            switch (link->id) {
            case SCAPEGOAT:
            case DARK_MAGIC_CURTAIN:
            case STRAY_LAMBS:
            case 0x1973:
            case LINEAR_ACCELERATOR_CANNON:
                Ov002_QueueRemoveSlotEffect(link->player, PLAYER_EFFECTS, link->id, 0);
                break;
            }
        }
        EFFECTS.resolveState = 100;
        return 1;
    }
    case 100:
        if (link->slot <= FIELD_SLOT &&
                ((FLAGS(PLAYER_OFFSET(link->player), link->slot) >> SLOT_ACTIVATION_PENDING_BIT) &
                        1)) {
            Ov002_QueueCommand(
                    (u16)((link->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CLEAR_SLOT_FLAG_ONE),
                    link->slot, 0, 0);
            return 1;
        }
        if (Ov002_RecheckFieldEffects()) {
            return 1;
        }
        EFFECTS.resolveState++;
        return 1;
    case 101:
        Ov002_DecideDuelWinner();
        if (--EFFECTS.count) {
            EFFECTS.resolveState = 1;
            return 1;
        }
        EFFECTS.resolveState++;
        /* fall through */
    case 102: {
        /* The count is now zero. The saved length still covers every link. */
        EFFECTS.suppressEvents = 1;
        for (index = EFFECTS.chainLength - 1; index >= 0; index--) {
            link = &LINKS[index];
            if (link->slot <= FIELD_SLOT) {
                if (SLOT(link->player, link->slot).card.id &&
                        SLOT(link->player, link->slot).faceUp &&
                        ((SLOT(link->player, link->slot).flags >>
                                        SLOT_SEND_TO_GRAVE_AFTER_CHAIN_BIT) &
                                1)) {
                    Ov002_SendSlotToGraveBySourceCardId(link->player, link->slot, 0, 0);
                }
            }
        }
        for (int pass = 0; pass < 2; pass++) {
            int player, i, id;
            player = TURN.turnPlayer ^ pass;
            for (i = 0; i < MONSTER_SLOTS; i++) {
                if (SLOT(player, i).card.id && SLOT(player, i).faceUp &&
                        !SLOT_PENDING(SLOT(player, i).flags) &&
                        Ov002_SlotHasEffect(player, i, EFFECT_KEY_CHAIN_LENGTH)) {
                    id = Ov002_GetSlotCardId(player, i);
                    switch (id) {
                    case BLAST_ASMODIAN:
                    case 0x1ae9:
                    case 0x1aea:
                        Ov002_TryTriggerEffect(
                                SLOT_TRIGGER(player, i, id), (u16)COPY(SLOT(player, i).card), 0);
                        break;
                    }
                }
            }
        }
        for (side = 0; side < 2; side++) {
            for (index = 0; index <= FIELD_SLOT; index++) {
                if (SLOT(side, index).card.id) {
                    id = Ov002_GetSlotCardId(side, index);
                    if (id == SPIRIT_REAPER || id == 0x1598) {
                        Ov002_QueueRemoveSlotEffect(side, index, EFFECT_KEY_TARGETED, 1);
                    }
                    Ov002_QueueRemoveSlotEffect(side, index, EFFECT_KEY_ACTIVATION, 1);
                    Ov002_QueueRemoveSlotEffect(side, index, EFFECT_KEY_SUMMON_TARGET, 1);
                    Ov002_QueueRemoveSlotEffect(side, index, EFFECT_KEY_CHAIN_LENGTH, 1);
                }
            }
        }
        EFFECTS.resolveState++;
        return 1;
    }
    case 103:
        if (Ov002_RecheckFieldEffects()) {
            return 1;
        }
        EFFECTS.suppressEvents = 0;
        EFFECTS.resolveState++;
        return 1;
    default:
        EFFECTS.resolving = 0;
        return 1;
    }
}

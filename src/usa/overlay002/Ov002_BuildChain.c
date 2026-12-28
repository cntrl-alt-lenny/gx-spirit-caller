#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"

extern Ov002Slot gOv002_SavedBattleSlots[], gOv002_SavedTargetSlot;
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int Card_TracksSpellActivation(int x);
extern int Ov002_DecideDuelWinner(void);
extern void Ov002_SendLinkMessage(int message, int header, void *payload, int bytes);
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetBattleCardIdBeforeAliases(Ov002Slot *);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_IsRemoteEffect(Ov002Effect *self);
extern void Ov002_QueuePackedEffect(int queue, u32 trigger, int copy, u32 value);
extern int Ov002_ShouldShowChainActivation(Ov002Effect *link);
extern int Ov002_CanReplyToChainLink(Ov002Effect *link);
extern int Ov002_RunChainReply(Ov002Effect *link, int side);
extern int Ov002_CheckPackedEffectActivation(u32 packed, u16 value, int extra);
extern void Ov002_SendLinkEvents(int askForReply);
extern int Ov002_RecheckBattlePositions(void);
extern int Ov002_RecheckFieldEffects(void);
extern int Ov002_StartEffect(void *effect, int previous);
extern int Ov002_HasStartEffectHandler(Ov002Effect *effect);
extern int Ov002_HasChooseEffectHandler(Ov002Effect *effect);
extern int Ov002_RunEffectChoice(Ov002Effect *effect, Ov002Effect *previous);
extern int Ov002_ShouldHighlightChainCard(Ov002Effect *effect);
extern void Ov002_CopyDuelBytes(void *destination, const void *source, int size);

/* Start and Choose each wait on zero, succeed on a positive result and fail on a negative. */
int Ov002_BuildChain(void) {
    int current = EFFECTS.current;
    Ov002Effect *link = &LINKS[current];
    Ov002Effect *previous = current > 0 ? link - 1 : 0;
    int count = EFFECTS.count;
    Ov002Effect *last = &LINKS[count - 1];
    int side, slot, id, trackActivation, result, i;

    switch (EFFECTS.buildState) {
    case 0:
        if (Ov002_DecideDuelWinner()) {
            return 1;
        }
        if (Ov002_RecheckBattlePositions()) {
            return 1;
        }
        EFFECTS.suppressEvents = 1;
        EFFECTS.current = 0;
        EFFECTS.scan = 0;
        Ov002_SendLinkEvents(0);
        EFFECTS.buildState++;
        return 1;
    case 1:
        if (Ov002_ShouldShowChainActivation(link)) {
            if (Ov002_ShouldHighlightChainCard(link)) {
                if (link->slot != NO_EFFECT_SLOT) {
                    Ov002_QueueCommand((u16)((link->player ? DUEL_CMD_PLAYER_BIT : 0) |
                                               DUEL_CMD_HIGHLIGHT_CARD),
                            link->slot, link->copy, 0);
                }
            } else {
                Ov002_QueueCardActivation(link->player, link->slot, link->copy);
            }
        }
        if (link->category == 0) {
            for (side = 0; side < 2; side++) {
                for (slot = 0; slot <= FIELD_SLOT; slot++) {
                    if (!SLOT(side, slot).faceUp) {
                        continue;
                    }
                    id = Ov002_GetSlotCardId(side, slot);
                    trackActivation = 0;
                    if (Card_IsMonster(id)) {
                        if (slot < MONSTER_SLOTS) { /* monster slot */
                        } else {
                            continue;
                        }
                    } else if (slot <= LAST_MONSTER_SLOT) {
                        continue;
                    }
                    if (Card_GetType(link->id) == CARD_TYPE_SPELL) {
                        if (Card_TracksSpellActivation(id)) {
                            trackActivation = 1;
                        }
                        switch (id) {
                        case 0x1520:
                            result = Card_GetIcon(link->id);
                            if (result == 0 || result == 5) {
                                trackActivation = 1;
                            }
                            break;
                        case SPELL_ABSORPTION:
                        case CURSE_OF_DARKNESS:
                            trackActivation = 1;
                            break;
                        case 0x16bb:
                            trackActivation = link->id == POT_OF_GREED;
                            break;
                        case 0x1964:
                        case 0x1982:
                            trackActivation = Card_GetIcon(link->id) == 0;
                            break;
                        }
                    } else if (Card_GetType(link->id) == CARD_TYPE_TRAP) {
                        switch (id) {
                        case CHAIN_BURST:
                            trackActivation = 1;
                            break;
                        case 0x1a22:
                        case 0x1a26:
                        case 0x1a37:
                            trackActivation = Card_GetIcon(link->id) == 1;
                            break;
                        }
                    }
                    if (trackActivation) {
                        Ov002_QueueAddSlotEffect(side, slot, EFFECT_KEY_ACTIVATION, 2, link->copy);
                    }
                }
            }
        }
        LINK_BUFFER.flags &= ~0x800;
        LINK_BUFFER.flags &= ~0x2000;
        EFFECTS.startState = 0;
        EFFECTS.choiceState = 0;
        EFFECTS.buildState++;
        return 1;
    case 2:
        EFFECTS.effect = link;
        if (link->startOK || !Ov002_HasStartEffectHandler(link)) {
            link->startOK = 1;
            EFFECTS.buildState += 2;
            return 1;
        }
        if (Ov002_IsRemoteEffect(link)) {
            Ov002_SendLinkMessage(LINK_START, EFFECTS.current, link, sizeof(Ov002Effect));
        }
        EFFECTS.buildState++;
        EFFECTS.handlerState = 0;
    case 3:
        if (!Ov002_IsRemoteEffect(link)) {
            result = Ov002_StartEffect(link, (int)previous);
            if (result) {
                link->startOK = (u16)(result > 0);
                LINK_BUFFER.flags |= 0x2000;
            }
        }
        if (LINK_BUFFER.startDone) {
            if (link->startOK) {
                EFFECTS.buildState++;
            } else {
                EFFECTS.buildState = 6;
            }
        }
        return 1;
    case 4:
        EFFECTS.effect = link;
        if (link->choiceOK || !Ov002_HasChooseEffectHandler(link)) {
            link->choiceOK = 1;
            EFFECTS.buildState += 2;
            return 1;
        }
        if (Ov002_IsRemoteEffect(link)) {
            Ov002_SendLinkMessage(LINK_CHOOSE, EFFECTS.current, link, sizeof(Ov002Effect));
        }
        EFFECTS.buildState++;
        EFFECTS.handlerState = 0;
    case 5:
        if (!Ov002_IsRemoteEffect(link)) {
            result = Ov002_RunEffectChoice(link, previous);
            if (result) {
                link->choiceOK = (u16)(result > 0);
                LINK_BUFFER.flags |= 0x800;
            }
        }
        if (LINK_BUFFER.choiceDone) {
            if (link->choiceOK) {
                EFFECTS.buildState++;
            } else {
                EFFECTS.buildState = 6;
            }
        }
        return 1;
    case 6:
        /* A failed step removes the link. The next entry slides into its place. */
        if (link->startOK && link->choiceOK) {
            if (TURN.linked) {
                Ov002_SendLinkMessage(LINK_CHAIN_ENTRY, EFFECTS.current, link, sizeof(Ov002Effect));
            }
            EFFECTS.current++;
            if (EFFECTS.current >= 2) {
                int side, slot, id;
                for (side = 0; side < 2; side++) {
                    for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                        if (!SLOT(side, slot).card.id || !SLOT(side, slot).faceUp) {
                            continue;
                        }
                        if (((SLOT(side, slot).flags >> 1) | (SLOT(side, slot).flags >> 2)) & 1) {
                            continue;
                        }
                        id = Ov002_GetSlotCardId(side, slot);
                        switch (id) {
                        case BLAST_ASMODIAN: {
                            if (Card_IsMonster(link->id) || link->category ||
                                    Ov002_SlotHasEffect(side, slot, EFFECT_KEY_CHAIN_LENGTH)) {
                                continue;
                            }
                            Ov002_QueueAddSlotEffect(side, slot, EFFECT_KEY_CHAIN_LENGTH, 3, 0);
                            break;
                        }
                        case 0x1aec:
                        case 0x1aed: {
                            if (side == TURN.turnPlayer && TURN.phase == MAIN_PHASE_1 &&
                                    !Ov002_SlotHasEffect(side, slot, id)) {
                                Ov002_QueueAddSlotEffect(side, slot, (u16)id, 2, 0);
                            }
                        }
                        }
                    }
                }
            }
        } else {
            if (link->slot <= FIELD_SLOT) {
                side = link->player;
                if ((SLOT(side, link->slot).flags >> 1) & 1) {
                    Ov002_QueueCommand(
                            (u16)((side ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CLEAR_SLOT_FLAG_ONE),
                            link->slot, 0, 0);
                }
            }
            if (--EFFECTS.count == 0) {
                if (EFFECTS.eventCount) {
                    EFFECTS.awaitingReply = 1;
                    EFFECTS.hasReply = 0;
                }
                EFFECTS.building = 0;
                EFFECTS.resolving = 0;
                EFFECTS.suppressEvents = 0;
                return 1;
            }
            for (i = EFFECTS.current; i < EFFECTS.count; i++) {
                Ov002_CopyDuelBytes(&LINKS[i], &LINKS[i + 1], sizeof(Ov002Effect));
            }
        }
        if (EFFECTS.current < EFFECTS.count) {
            EFFECTS.buildState = 1;
            return 1;
        }
        EFFECTS.buildState++;
    case 7:
        if (Ov002_RecheckFieldEffects()) {
            return 1;
        }
        if (Ov002_DecideDuelWinner()) {
            return 1;
        }
        if (EFFECTS.count < 2) {
            EFFECTS.buildState = 11;
            return 1;
        }
        EFFECTS.buildState++;
        return 1;
    case 8:
        while (EFFECTS.scan < count) {
            Ov002LinkLocation *entry = &gOv002_Chain_LinkLocations[EFFECTS.scan];
            int location = entry->slot;
            Ov002_QueueCommand(
                    (u16)((entry->player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_CHAIN_LINK),
                    (u16)location, (u16)(EFFECTS.scan + 1), 0);
            EFFECTS.scan++;
            count = EFFECTS.count;
        }
        EFFECTS.buildState += 3;
        return 1;
    case 11:
        if (count >= MAX_CHAIN_LINKS || !Ov002_CanReplyToChainLink(last)) {
            break;
        }
        if (Card_IsMonster(last->id)) {
            int side, slot, added;
            u32 trigger;
            int copy;
            added = 0;
            for (i = 0; i < 2; i++) {
                side = TURN.turnPlayer ^ i;
                for (slot = 0; slot < MONSTER_SLOTS; slot++) {
                    if (Ov002_GetSlotCardId(side, slot) != SKULL_DESCOVERY_KNIGHT ||
                            !SLOT(side, slot).faceUp ||
                            (((SLOT(side, slot).flags >> 1) | (SLOT(side, slot).flags >> 2)) & 1)) {
                        continue;
                    }
                    trigger = (((u32)side << 31) & 0x80000000) | 0x200000 |
                              (((u32)slot << 16) & 0x1f0000) | SKULL_DESCOVERY_KNIGHT;
                    copy = COPY(SLOT(side, slot).card);
                    if (Ov002_CheckPackedEffectActivation(trigger, (u16)copy, added)) {
                        Ov002_QueuePackedEffect(APPEND_REPLY, trigger, (u16)copy, added);
                        added++;
                    }
                }
                if (side == BATTLE.player &&
                        Ov002_GetBattleCardIdBeforeAliases(gOv002_SavedBattleSlots) ==
                                SKULL_DESCOVERY_KNIGHT) {
                    trigger = (((u32)side << 31) & 0x80000000) | 0x200000 |
                              (((u32)BATTLE.slot << 16) & 0x1f0000) | SKULL_DESCOVERY_KNIGHT;
                    copy = COPY(BATTLE.savedSlots[0].card);
                    if (Ov002_CheckPackedEffectActivation(trigger, (u16)copy, added)) {
                        Ov002_QueuePackedEffect(APPEND_REPLY, trigger, (u16)copy, added);
                        added++;
                    }
                }
                if (side == BATTLE.other &&
                        Ov002_GetBattleCardIdBeforeAliases(&gOv002_SavedTargetSlot) ==
                                SKULL_DESCOVERY_KNIGHT) {
                    trigger = (((u32)side << 31) & 0x80000000) | 0x200000 |
                              (((u32)BATTLE.otherSlot << 16) & 0x1f0000) | SKULL_DESCOVERY_KNIGHT;
                    copy = COPY(BATTLE.savedSlots[1].card);
                    if (Ov002_CheckPackedEffectActivation(trigger, (u16)copy, added)) {
                        Ov002_QueuePackedEffect(APPEND_REPLY, trigger, (u16)copy, added);
                        added++;
                    }
                }
            }
            if (added) {
                EFFECTS.buildState = 1;
                return 1;
            }
        }
        EFFECTS.chainReplyState = 0;
        EFFECTS.hasReply = 0;
        EFFECTS.buildState++;
    case 12:
        /* Offer the other side the first reply, then the side that added the last link. */
        if (Ov002_RunChainReply(last, 1 - last->player)) {
            if (EFFECTS.hasReply) {
                EFFECTS.buildState = 1;
            } else {
                EFFECTS.buildState++;
            }
        }
        return 1;
    case 13:
        EFFECTS.chainReplyState = 0;
        EFFECTS.hasReply = 0;
        EFFECTS.buildState++;
    case 14:
        if (Ov002_RunChainReply(last, last->player)) {
            if (EFFECTS.hasReply) {
                EFFECTS.buildState = 1;
            } else {
                EFFECTS.buildState++;
            }
        }
        return 1;
    }
    EFFECTS.building = 0;
    EFFECTS.resolving = 1;
    EFFECTS.resolveState = 0;
    EFFECTS.chainLength = EFFECTS.count;
    EFFECTS.suppressEvents = 0;
    EFFECTS.eventCount = 0;
    EFFECTS.awaitingReply = 0;
    return 1;
}

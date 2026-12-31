#include "../game/ov002_chain.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_event_detail.h"
#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_battle.h"
#include "game/ov002_command_ids.h"
#include "../game/ov002_field.h"
#include "../game/ov002_turn.h"
#include "../game/card_text.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern unsigned int Card_GetType(int id);
extern int Card_GetAttack(int id);
extern int Card_GetAttackOrUnknown(int id);
extern void Ov002_QueueAddSlotEffect(
        int player, int slot, unsigned short effectKey, int kindAndParameter, unsigned short value);

#define DRAWN_CARD DUEL.players[player & 1].deck[i]

/* A zero reason means a normal draw. After the blocker checks, queue even an overdraw,
 * but skip card events when the Deck cannot supply all the draws. */
int Ov002_QueueDrawCards(int player, int count, int reason) {
    int crushVirus, devastationVirus, secondSight, special, anyWatcher, overflow;
    u32 other;
    int i;
    int cardId;
    Ov002EventDetail drawn, appropriated;

    crushVirus = Ov002_SlotHasEffect(player, PLAYER_EFFECTS, CRUSH_CARD_VIRUS);
    devastationVirus = Ov002_SlotHasEffect(player, PLAYER_EFFECTS, DECK_DEVASTATION_VIRUS);
    secondSight = Ov002_SlotHasEffect(player, PLAYER_EFFECTS, PIKERU_S_SECOND_SIGHT);
    special = reason == HIRO_S_SHADOW_SCOUT ? 1 : 0;
    anyWatcher = secondSight | (devastationVirus | (special | crushVirus));
    overflow = (u32)count > DUEL.players[player & 1].deckCount ? 1 : 0;
    if (count <= 0) {
        return 0;
    }
    if (TURN.phase != DRAW_PHASE) {
        other = 1 - player;
        if (Ov002_CountActiveMonstersOfIncludingBattle(other, PROTECTOR_OF_THE_SANCTUARY) != 0) {
            Ov002_QueueShowActiveCardEffects(other, PROTECTOR_OF_THE_SANCTUARY);
            return 0;
        }
    } else if (player == TURN.turnPlayer) {
        if (Ov002_SlotHasCurrentTurnEffectValue(player, PLAYER_EFFECTS, PENALTY_GAME, 0) != 0) {
            Ov002_QueueShowCardEffect(1 - player, PENALTY_GAME);
            return 0;
        }
    }
    Ov002_BeginEventGroup();
    for (i = 0; i < count; i++) {
        int command = player ? DUEL_CMD_PLAYER_BIT : 0;
        int byEffect = reason ? 1 : 0;

        command |= DUEL_CMD_DRAW_CARDS;
        Ov002_QueueCommand((u16)command, (u16)byEffect, 1, 0);
        if (!overflow) {
            drawn.draw.player = player;
            drawn.draw.hasReason = reason != 0;
            drawn.draw.copy = COPY(DRAWN_CARD);
            Ov002_RecordEvent(EVENT_CARD_DRAWN, *(u32 *)&drawn);
            if (anyWatcher) {
                cardId = DRAWN_CARD.id;
                Ov002_QueueSendCardId(player, cardId);
                Ov002_QueueShowHandCard(player, COPY(DRAWN_CARD));
                if (crushVirus && Card_IsMonster(cardId) && Card_GetAttack(cardId) >= 1500) {
                    Ov002_QueueAddPlayerEffect(
                            player, CRUSH_CARD_VIRUS, 2, (u16)COPY(DRAWN_CARD));
                }
                if (devastationVirus && Card_IsMonster(cardId) &&
                        Card_GetAttackOrUnknown(cardId) <= 1500) {
                    if (!Ov002_SlotHasEffectValue(
                                player, PLAYER_EFFECTS, PARASITE_PARACIDE, COPY(DRAWN_CARD))) {
                        Ov002_QueueAddPlayerEffect(
                                player, DECK_DEVASTATION_VIRUS, 2, (u16)COPY(DRAWN_CARD));
                    }
                }
                if (special && Card_GetType(cardId) == CARD_TYPE_SPELL) {
                    Ov002_QueueAddPlayerEffect(
                            player, HIRO_S_SHADOW_SCOUT, 2, (u16)COPY(DRAWN_CARD));
                }
            }
            switch (DRAWN_CARD.id) {
            case PARASITE_PARACIDE:
                if (Ov002_SlotHasEffectValue(
                            player, PLAYER_EFFECTS, PARASITE_PARACIDE, COPY(DRAWN_CARD))) {
                    if (!Ov002_TryTriggerEffect(
                                (((u32)player << 31) & 0x80000000) | 0x2500000 | 0x30000000 |
                                        (u16)DRAWN_CARD.id,
                                (u16)COPY(DRAWN_CARD), *(u32 *)&drawn)) {
                        Ov002_QueueUpdateEffectNodeToClear(
                                player, PLAYER_EFFECTS, PARASITE_PARACIDE, COPY(DRAWN_CARD));
                    }
                }
                break;
            case WATAPON:
                if (reason) {
                    Ov002_TryTriggerEffect(
                            (((u32)player << 31) & 0x80000000) | 0x500000 | (u16)DRAWN_CARD.id,
                            (u16)COPY(DRAWN_CARD), 0);
                }
                break;
            }
        }
    }
    Ov002_EndEventGroup();
    if (overflow) {
        return 0;
    }
    Ov002_AddCountersToActiveCardsOf(player, SOLEMN_WISHES, 1);
    other = 1 - player;
    for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
        if (Ov002_IsCardActiveAt(other, i, APPROPRIATE)) {
            appropriated.draw.player = player;
            appropriated.draw.hasReason = 1;
            appropriated.draw.copy = 0;
            Ov002_TryTriggerEffect(CARD_TRIGGER(TRIGGER_BITS(EVENT_CARD_DRAWN), other, i,
                                           SLOT(other, i).card.id),
                    (u16)COPY(SLOT(other, i).card), *(u32 *)&appropriated);
        }
    }
    if (reason) {
        int slot;
        /* A byte for each player drawing. */
        int amount = count << (player * 8);

        for (i = 0; i < 2; i++) {
            for (slot = FIRST_BACK_ROW; slot < FIELD_SLOT; slot++) {
                if (SLOT(i, slot).card.id == GREED && SLOT(i, slot).faceUp != 0 &&
                        !((SLOT(i, slot).flags >> 1 | SLOT(i, slot).flags >> 2) & 1)) {
                    Ov002_QueueAddSlotEffect(i, slot, GREED, 1, (u16)amount);
                }
            }
        }
    }
    if (!reason && Ov002_SlotHasEffect(player, PLAYER_EFFECTS, 0x1911)) {
        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            if (Ov002_IsCardActiveAt(player, i, 0x1911)) {
                Ov002_TryTriggerEffect(
                        CARD_TRIGGER(TRIGGER_BITS(EVENT_CARD_DRAWN), player, i, 0x1911),
                        (u16)COPY(SLOT(player, i).card), 0);
            }
        }
    }
    if (TURN.phase == 0 && TURN.turnPlayer == player) {
        for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
            if (Ov002_IsCardActiveAt(player, i, HEART_OF_THE_UNDERDOG) &&
                    !((SLOT(player, i).flags >> 5) & 1)) {
                if (Ov002_TryTriggerEffect(SLOT_TRIGGER(player, i, HEART_OF_THE_UNDERDOG),
                            (u16)COPY(SLOT(player, i).card), 0)) {
                    Ov002_QueueSetSlotFlag(player, i, 5, 1);
                }
            }
        }
        /* Each unused Destiny Hero - Dasher in the Grave. */
        for (i = 0; i < DUEL.players[player & 1].graveCount; i++) {
            Ov002CardWord *entry = &DUEL.players[player & 1].grave[i];
            int copy = COPY_AT(entry);

            if (entry->id == DESTINY_HERO_DASHER && !entry->used &&
                    !Ov002_HasPendingEffectForCopy(copy)) {
                /* Dasher's trigger, from the Grave */
                Ov002_TryTriggerEffect(
                        (((u32)player << 31) & 0x80000000) | 0x4e1a61, (u16)copy, 0);
            }
        }
    }
    for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
        if (Ov002_IsCardActiveAt(other, i, SILENT_MAGICIAN_LV4)) {
            Ov002_QueueAddSlotEffect(other, i, SILENT_MAGICIAN_LV4, 3, 0);
        }
    }
    return 1;
}

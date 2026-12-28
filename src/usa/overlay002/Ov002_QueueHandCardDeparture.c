#include "game/ov002_decision_cards.h"
#include "../game/ov002_field.h"
#include "../game/ov002_duel.h"
#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"

enum { HAND_COST = 1, HAND_LIMIT = 2, EVENT_DISCARD = 29, EVENT_LEFT_FOR_PILE = 30 };

typedef struct {
    u32 copy : 9;
    u32 side : 1;
    u32 bit10 : 1;
    u32 sourcePlayer : 1;
    u32 destination : 4;
    u32 unused : 16;
} HandDeparture;
extern unsigned int Card_GetType(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_GoesToGrave(int copy);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueShowCardEffect(int player, int cardId);
extern int Ov002_QueueLoseLifePointsByEffect(int side, int amount, int check, int card);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);
extern void Ov002_AddCountersToActiveCardsOf(int player, int cardId, int amount);
extern void Ov002_QueueMarkPlayerActiveCardsById(int player, int cardId);
extern void Ov002_TriggerForcedRequisition(int player);

void Ov002_QueueHandCardDeparture(int player, Ov002CardWord *card, int flags, int destination,
        int discard, int reason) {
    int opposing = (flags & 1) > 0 ? 1 : 0;
    int event = discard != 0 ? EVENT_DISCARD : EVENT_LEFT_FOR_PILE;
    HandDeparture details = {0};
    if (destination == GRAVE) {
        if (Ov002_GoesToGrave(COPY_AT(card)) == 0) {
            destination = REMOVED;
        }
    }
    details.copy = COPY_AT(card);
    details.side = player;
    details.bit10 = 0;
    details.sourcePlayer = player ^ opposing;
    details.destination = destination;
    if (flags & 0x1000) {
        Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_TRIBUTE_CARD), HAND,
                (u16)destination, (u16)details.copy);
    } else if (destination == REMOVED) {
        Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_FROM_PLAY),
                HAND, (u16)flags, (u16)(COPY_AT(card)));
    } else {
        int side = card->player;
        int copy = side + card->index * 2;
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, (u16)(((copy & 0x3ff) << 6) | ((player & 1) |
                (HAND << 1))), (side & 1) | (GRAVE << 1) | (1 << 6), (u16)flags);
    }
    if (destination == GRAVE) {
        flags = 0;
        switch (card->id) {
        case MAKYURA_THE_DESTRUCTOR:
            Ov002_QueueCardActivation(card->player, GRAVE, card->player + card->index * 2);
            /* fall through */
        case MANTICORE_OF_DARKNESS:
            Ov002_AddPlayerEffect(card->player, (u16)card->id, 1, (u16)(card->player +
                    card->index * 2));
            break;
        case 0x1175:
        case 0x11bc:
        case DESPAIR_FROM_THE_DARK:
        case 0x1655:
        case 0x1793:
        case 0x1794:
        case 0x1799:
            if (opposing != 0) {
                if (player == card->player) {
                    flags = 1;
                }
            }
            break;
        case 0x1185:
        case SKULL_MARK_LADYBUG:
        case SWORD_OF_DEEP_SEATED:
        case ARCHFIEND_OF_GILFER:
        case 0x1687:
        case 0x16f5:
        case NIGHT_ASSAILANT:
        case 0x17c5:
        case 0x1828:
        case OJAMAGIC:
        case DANDYLION:
            flags = 1;
            break;
        case 0x1965:
        case 0x1966:
        case 0x1968:
        case 0x1969:
        case 0x1b3e:
        case 0x1b3f:
            if (reason == 0 && discard != 0) {
                flags = 1;
            } else {
                flags = 0;
            }
            break;
        }
        if (flags != 0) {
            Ov002_TryTriggerEffect(((u32)card->player << 31 & 0x80000000) |
                    ((u32)event << 25 & 0x7e000000) | 0x4e0000 | (u16)card->id,
                    (u16)(card->player + card->index * 2), *(u32 *) & details);
        }
        if (opposing != 0 && reason == 0 && discard != 0 && player == card->player) {
            Ov002_QueueMarkPlayerActiveCardsById(player, BLESSINGS_OF_THE_NILE);
        }
        if (Card_GetType(card->id) == 9) {
            int i;
            for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                if (Ov002_IsCardActiveAt(card->player, i, MIRACLE_JURASSIC_EGG) != 0) {
                    Ov002_QueueSetSlotFlag(card->player, i, 5, 1);
                }
            }
        }
    }
    Ov002_RecordEvent((u16)event, *(u32 *) & details);
    if (discard != 0) {
        if (player == card->player && destination == GRAVE) {
            Ov002_AddCountersToActiveCardsOf(1 - player, MAGICAL_THORN, 1);
        }
        Ov002_TriggerForcedRequisition(player);
        if (reason != HAND_LIMIT) {
            if (Card_GetType(card->id) == 1) {
                Ov002_AddPlayerEffect(player, SUPER_REJUVENATION, 2, 0);
            }
        }
    }
    if (reason == HAND_COST) {
        if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, GRAVEROBBER, COPY_AT(card)) !=
                0) {
            Ov002_QueueShowCardEffect(player, GRAVEROBBER);
            Ov002_QueueLoseLifePointsByEffect(player, 2000, 0, GRAVEROBBER);
        }
    }
}


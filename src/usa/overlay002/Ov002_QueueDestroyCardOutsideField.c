#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "game/ov002_decision_cards.h"

/* Named as in ov002_effect_cards.h, which clashes with ov002_decision_cards.h. */
enum { WINGED_KURIBOH = 0x18aa, BABYCERASAURUS = 0x1a8f };

enum { EVENT_LEFT_FOR_PILE = 30 };      /* the destination is the graveyard or the removed cards */

/* A trigger word: 0x200000 is for a card on the field, 0x400000 for one that is not. */
#define PILE_TRIGGER (EVENT_LEFT_FOR_PILE << 25)
#define PLAYER_BIT(player) (((player) << 31) & 0x80000000)

typedef union {
    u32 value;
    struct {
        u32 copy : 9;
        u32 player : 1;
        u32 alwaysSet : 1;
        u32 causingPlayer : 1;
        u32 destination : 4;
        u32 pad16 : 16;
    } bits;
} PileEvent;

extern u32 Card_GetType(int id);
extern int Card_IsMonster(int id);
extern int Card_IsFusion(int id);
extern int Card_IsToken(int id);
extern int Card_IsArchfiend(int id);
extern int Ov002_FindInDeckById(int player, int id);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_IsCardProhibited(int cardId, int copy);
extern int Ov002_GoesToGrave(int copy);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_AddPlayerEffect(int player, int effectId, int kindAndParameter, int value);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);

/* Queues the command, then starts what answers to it: effects of the card itself and of cards on
 * the field. opposing is 1 if the other player causes it. */
void Ov002_QueueDestroyCardOutsideField(int player, int area, int unused,
        const Ov002CardWord *card, int opposing) {
    int nonTokenToGrave;
    int id = card->id;
    int owner = card->player;
    int skipGrave = Ov002_GoesToGrave(card->player + (card->index << 1)) == 0;
    int pending;

    nonTokenToGrave = 0;
    if (!skipGrave) {
        nonTokenToGrave = Card_IsToken(id) == 0;
    }
    PileEvent event = {0};
    pending = 0;
    event.bits.copy = card->player + (card->index << 1);
    event.bits.player = player;
    event.bits.alwaysSet = 1;
    event.bits.causingPlayer = player ^ opposing;
    event.bits.destination = skipGrave ? REMOVED : GRAVE;

    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_DESTROY_CARD), (u16)area,
            (u16)((u8)event.bits.destination | ((u8)(opposing & 15) << 8)), (u16)event.bits.copy);
    switch (id) {
    case 0x106d:
        if (!skipGrave && opposing && area == DECK) {
            pending = 1;
        }
        break;
    case 0x1793:
    case 0x1794:
    case 0x1799:
        if (!skipGrave && opposing && area == HAND && owner == player) {
            pending = 1;
        }
        break;
    case NIGHT_ASSAILANT:
    case 0x1828:
    case OJAMAGIC:
        if (!skipGrave && area == HAND) {
            pending = 1;
        }
        break;
    case DESPAIR_FROM_THE_DARK:
    case 0x1655:
        if (!skipGrave && opposing && owner == player) {
            pending = 1;
        }
        break;
    case 0x1185:
    case SKULL_MARK_LADYBUG:
    case SWORD_OF_DEEP_SEATED:
    case ARCHFIEND_OF_GILFER:
    case 0x14e9:
    case GRANADORA:
    case 0x1687:
    case 0x16f5:
    case 0x17c5:
    case DANDYLION:
    case BABYCERASAURUS:
    case 0x1aba:
        if (!skipGrave) {
            pending = 1;
        }
        break;
    case 0x1a62:
        if (!skipGrave) {
            u8 turns = (owner == DUEL.turnPlayer) + 1;

            Ov002_AddPlayerEffect(owner, (u16)id, (u16)(1 | (turns << 4)),
                    (u16)(card->player + (card->index << 1)));
        }
        break;
    }
    if (id == WINGED_KURIBOH && Ov002_FindInDeckById(player, 0x1445) >= 0) {
        Ov002_TryTriggerEffect(PLAYER_BIT(player) |
                (PILE_TRIGGER | 0x400000 | (NO_EFFECT_SLOT << 16) | 0x1445), 0, event.value);
    }
    if (nonTokenToGrave && Card_IsMonster(id) && Card_IsArchfiend(id)) {
        int i;

        for (i = 0; i < 2; i++) {
            if (Ov002_IsCardActiveAt(i, FIELD_SLOT, PANDEMONIUM)) {
                Ov002_TryTriggerEffect(PLAYER_BIT((u32)i) | PILE_TRIGGER |
                        (((owner != i) << 24) & 0x1000000) |
                        (0x200000 | (FIELD_SLOT << 16) | PANDEMONIUM),
                        (u16)(DUEL.players[i & 1].slots[FIELD_SLOT].card.player +
                        (DUEL.players[i & 1].slots[FIELD_SLOT].card.index << 1)), event.value);
            }
        }
    }
    if (nonTokenToGrave && Card_IsFusion(id)) {
        int i;

        for (i = 0; i < 2; i++) {
            if (Ov002_IsCardActiveAt(i, FIELD_SLOT, CENTRIFUGAL_FIELD)) {
                Ov002_TryTriggerEffect(PLAYER_BIT((u32)i) | PILE_TRIGGER |
                        (((owner != i) << 24) & 0x1000000) |
                        (0x200000 | (FIELD_SLOT << 16) | CENTRIFUGAL_FIELD),
                        (u16)(DUEL.players[i & 1].slots[FIELD_SLOT].card.player +
                        (DUEL.players[i & 1].slots[FIELD_SLOT].card.index << 1)), event.value);
            }
        }
    }
    if (Card_GetType(id) == 9 && nonTokenToGrave) {
        int i;

        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            if (Ov002_IsCardActiveAt(owner, i, MIRACLE_JURASSIC_EGG)) {
                Ov002_QueueSetSlotFlag(owner, i, 5, 1);
            }
        }
    }
    {
        int allowed = Ov002_IsCardProhibited(id, card->player + (card->index << 1)) == 0;

        switch (id) {
        case MAKYURA_THE_DESTRUCTOR:
            if (allowed && nonTokenToGrave) {
                Ov002_QueueCardActivation(owner, GRAVE, card->player + (card->index << 1));
                Ov002_AddPlayerEffect(owner, (u16)id, 1, (u16)(card->player + (card->index << 1)));
            }
            break;
        case MANTICORE_OF_DARKNESS:
            if (allowed && nonTokenToGrave) {
                Ov002_AddPlayerEffect(owner, (u16)id, 1, (u16)(card->player + (card->index << 1)));
            }
            break;
        case DARK_NECROFEAR:
            if (player == owner && nonTokenToGrave && opposing) {
                Ov002_AddPlayerEffect(player, (u16)card->id, 1,
                        (u16)(card->player + (card->index << 1)));
            }
            break;
        case VAMPIRE_LORD:
            if (player == owner && nonTokenToGrave && opposing) {
                int turns;

                if (owner == DUEL.turnPlayer) {
                    turns = (DUEL.phase != DRAW_PHASE) << 1;
                } else {
                    turns = 1;
                }
                Ov002_AddPlayerEffect(owner, (u16)id, (u16)(1 | ((u8)(turns & 15) << 4)),
                        (u16)(card->player + (card->index << 1)));
            }
            break;
        case SACRED_PHOENIX_OF_NEPHTHYS:
            if (nonTokenToGrave) {
                int turns;

                if (owner == DUEL.turnPlayer) {
                    turns = (DUEL.phase != DRAW_PHASE) << 1;
                } else {
                    turns = 1;
                }
                Ov002_AddPlayerEffect(owner, (u16)id, (u16)(1 | ((u8)(turns & 15) << 4)),
                        (u16)(card->player + (card->index << 1)));
            }
            break;
        }
    }
    if (pending) {
        Ov002_TryTriggerEffect(PLAYER_BIT(owner) | (PILE_TRIGGER | 0x400000 | (GRAVE << 16)) |
                (u16)id, (u16)(card->player + (card->index << 1)), event.value);
    }
    Ov002_RecordEvent(EVENT_LEFT_FOR_PILE, event.value);
}

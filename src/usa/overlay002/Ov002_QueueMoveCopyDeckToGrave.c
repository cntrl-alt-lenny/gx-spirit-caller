#include "../game/ov002_effect.h"
#include "../game/ov002_field.h"
#include "game/ov002_command_ids.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

/* Ov002_QueueSendDeckTop records it too, also for cards that are removed from play instead. */
#define EVENT_SENT_FROM_DECK 0x1c
/* That event in bits 25 to 30, category 2 (off the field) and the grave as the place. */
#define SENT_FROM_DECK_TRIGGER (0x4e0000 | 0x38000000)

#define TYPE_DINOSAUR 9             /* Inferred: Miracle Jurassic Egg asks for it. */

extern u32 Card_GetType(int id);
extern int Card_IsFusion(int id);

/* Fusion Monsters come from the Fusion Deck. The card goes to its owner's grave, where some cards
 * trigger, three of them only when the opponent's effect sent them. */
void Ov002_QueueMoveCopyDeckToGrave(int player, int copy, int opposingEffect) {
    int owner;
    int id;
    int area;
    Ov002PileDeparture event;

    id = DUEL.records[copy].id;
    owner = copy & 1;
    area = Card_IsFusion(id) ? EXTRA_DECK : DECK;
    event.sourcePlayer = player ^ opposingEffect;
    event.player = player;
    event.destination = GRAVE;
    event.copy = copy;
    event.bit10 = 0;

    /* 0x5c is the grave as the target area, with index 1. Ov002_PlaceCardAt ignores the index for
     * the grave: the card goes to its end. */
    Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
            (u16)((player & 1) | ((area & 31) << 1) | ((copy & 1023) << 6)),
            (owner & 1) | 0x5c, opposingEffect ? 1 : 0);
    switch (id) {
    case MAKYURA_THE_DESTRUCTOR:
        Ov002_QueueCardActivation(owner, GRAVE, copy);
        /* fall through */
    case MANTICORE_OF_DARKNESS:
        Ov002_QueueAddPlayerEffect(owner, (u16)id, 1, (u16)copy);
        break;
    case PENGUIN_KNIGHT:
    case DESPAIR_FROM_THE_DARK:
    case 0x1655:
        if (!opposingEffect) {
            break;
        }
        /* fall through */
    case 0x1185:
    case SKULL_MARK_LADYBUG:
    case SWORD_OF_DEEP_SEATED:
    case ARCHFIEND_OF_GILFER:
    case 0x1687:
    case 0x16f5:
    case 0x17c5:
    case DANDYLION:
        Ov002_TryTriggerEffect(
                ((owner << 31) & 0x80000000) | SENT_FROM_DECK_TRIGGER | (u16)id,
                (u16)copy, event.raw);
        break;
    }
    if (Card_GetType(id) == TYPE_DINOSAUR) {
        int slot;

        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_IsCardActiveAt(owner, slot, MIRACLE_JURASSIC_EGG)) {
                Ov002_QueueSetSlotFlag(owner, slot, 5, 1);
            }
        }
    }
    Ov002_RecordEvent(EVENT_SENT_FROM_DECK, event.raw);
}

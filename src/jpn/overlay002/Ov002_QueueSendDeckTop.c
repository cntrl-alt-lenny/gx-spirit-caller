#include "../game/ov002_field.h"
#include "game/ov002_command_ids.h"
#include "game/ov002_decision_cards.h"

#define EVENT_SENT_FROM_DECK 0x1c
/* That event in bits 25 to 30, category 2 (off the field) and the grave as the place. */
#define SENT_FROM_DECK_TRIGGER (0x4e0000 | 0x38000000)

#define TYPE_DINOSAUR 9             /* Inferred: Miracle Jurassic Egg asks for it. */

typedef struct {
    u32 copy : 9;
    u32 player : 1;
    u32 bit10 : 1;
    u32 sourcePlayer : 1;
    u32 area : 4;
    u32 pad16 : 16;
} SentEvent;

extern unsigned int Card_GetType(int id);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_GetRemoveInsteadMask(void);
extern int Ov002_GoesToGrave(int copy);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);

/* Record a departure for each card, including those removed instead of reaching the Graveyard. */
void Ov002_QueueSendDeckTop(int player, int count, int opposingEffect, int flags) {
    int i;
    int slot;
    Ov002CardWord *card;
    SentEvent event;

    if ((u32)count >= DUEL.players[player & 1].deckCount) {
        count = DUEL.players[player & 1].deckCount;
    }
    Ov002_QueueCommand((u16)((player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SEND_DECK_TOP),
            (u16)count, (u16)(flags | Ov002_GetRemoveInsteadMask()), (u16)opposingEffect);
    Ov002_BeginEventGroup();
    i = 0;
    if (count > 0) {
        card = DUEL.players[player & 1].deck;
        do {
            int id = card->id;
            int area = flags ? REMOVED : GRAVE;

            if (!flags) {
                if (Ov002_GoesToGrave((card->player + (card->index << 1))) == 0) {
                    area = REMOVED;
                }
            }
            event.sourcePlayer = player ^ opposingEffect;
            event.player = player;
            event.area = area;
            event.copy = (card->player + (card->index << 1));
            event.bit10 = 0;
            if (area == GRAVE) {
                switch (id) {
                case MAKYURA_THE_DESTRUCTOR:
                    Ov002_QueueCardActivation(card->player, GRAVE, (card->player +
                            (card->index << 1)));
                    /* fall through */
                case MANTICORE_OF_DARKNESS:
                    Ov002_AddPlayerEffect(card->player, (u16)card->id, 1, (u16)(card->player +
                            (card->index << 1)));
                    break;
                case 0x106d:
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
                            ((player << 31) & 0x80000000) | SENT_FROM_DECK_TRIGGER | (u16)card->id,
                            (u16)(card->player + (card->index << 1)), *(u32 *)&event);
                    break;
                }
                if (Card_GetType(id) == TYPE_DINOSAUR) {
                    for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
                        if (Ov002_IsCardActiveAt(card->player, slot, MIRACLE_JURASSIC_EGG)) {
                            Ov002_QueueSetSlotFlag(card->player, slot, 5, 1);
                        }
                    }
                }
            }
            Ov002_RecordEvent(EVENT_SENT_FROM_DECK, *(u32 *)&event);
            i++;
            card++;
        } while (i < count);
    }
    Ov002_EndEventGroup();
}

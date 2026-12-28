#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

/* The card as the "returned from the Grave" event and its triggers receive it. */
struct ReturnedCard { u32 copy:9; u32 player:1; u32 bit10:1; u32 :21; };

enum { EVENT_RETURNED_FROM_GRAVE = 0x1a };

extern int Ov002_GetGravePositionByWord(int player, Ov002CardWord *card);
extern int Card_IsFusion(int id);
extern int Card_IsRoid(int id);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);

/* A Fusion monster goes to the Extra Deck. Only a return to hand posts an event.
 * The position test also accepts zero, the result when the card is absent. */
int Ov002_ReturnGraveCardToHandOrExtra(Ov002Effect *effect, u32 player, Ov002CardWord *card) {
    int cardId;
    u32 copy;
    u32 handCount;
    u16 side;
    u32 offset;
    u32 opposingEffect;
    u32 area;
    struct ReturnedCard returned;
    int i;
    if (Ov002_GetGravePositionByWord(player, card) >= 0) {
        cardId = card->id;
        copy = card->player + (card->index << 1);
        opposingEffect = effect->player == player ? 0 : 1;
        side = player & 1;
        offset = side * sizeof(Ov002Player);
        handCount = DUEL.players[side].handCount;
        area = Card_IsFusion(cardId) ? EXTRA_DECK : HAND;
        /* The two halfwords are Ov002MoveLocation: player, area, index. */
        Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
                (u16)(((copy << 22) >> 16) | (side | (GRAVE << 1))),
                (u16)((side | ((area << 27) >> 26)) | ((handCount << 22) >> 16)), opposingEffect);
        if (Card_IsFusion(cardId) == 0) {
            returned.player = player;
            returned.bit10 = 1;
            returned.copy = copy;
            Ov002_QueueShowHandCard(player, copy);
            if (Card_IsRoid(cardId) != 0) {
                for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
                    if (Ov002_IsCardActiveAt(player, i, 0x1a50) != 0) {
                        Ov002CardWord *source =
                                &((Ov002Player *)((char *)&DUEL + offset))->slots[i].card;
                        Ov002_TryTriggerEffect(
                                CARD_TRIGGER(TRIGGER_BITS(EVENT_RETURNED_FROM_GRAVE), player, i,
                                        0x1a50),
                                (u16)(source->player + (source->index << 1)), *(u32 *)&returned);
                    }
                }
            }
            Ov002_RecordEvent(EVENT_RETURNED_FROM_GRAVE, *(u32 *)&returned);
        }
        return 1;
    }
    return 0;
}

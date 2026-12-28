#include "game/card_ids.h"
#include "../game/ov002_battle.h"

typedef union {
    u32 packed;
    struct {
        u32 copy : 9;
        u32 player : 1;
        u32 bit10 : 1;
        u32 : 21;
    } bits;
} AddToHandEvent;

/* A place of the move command: the player in bit 0, the area from bit 1, the value from bit 6. */
#define COPY_PLACE(side, area, value) \
    ((u16)(((u32)((value) << 22) >> 16) | ((side) | ((area) << 1))))

extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
extern void Ov002_RecordEvent(int event, u32 details);

/* Returns 0 if the copy is not in the player's deck. */
int Ov002_QueueMoveCopyDeckToHand(int player, Ov002CardWord *card, int show) {
    u32 side = player & 1;
    u32 copy = COPY_AT(card);
    u32 i = 0;

    if (i < DUEL.players[side].deckCount) {
        Ov002Player *state = &DUEL.players[side];
        Ov002CardWord *entry = state->deck;

        do {
            if (copy == COPY_AT(entry)) {
                AddToHandEvent event;
                u32 handCount = DUEL.players[side].handCount;

                event.bits.player = player;
                event.bits.bit10 = 1;
                event.bits.copy = copy;
                Ov002_QueueCommand(DUEL_CMD_MOVE_COPY, COPY_PLACE(side, DECK, copy),
                        COPY_PLACE(side, HAND, handCount), 0);
                if (show != 0) {
                    Ov002_QueueShowHandCard(player, copy);
                }
                {
                    int id = card->id;

                    switch (id) {
                    case WATAPON:
                        Ov002_TryTriggerEffect(((player << 31) & 0x80000000) | 0x500000 | (u16)id,
                                (u16)copy, 0);
                        break;
                    }
                }
                Ov002_RecordEvent(26, event.packed);
                return 1;
            }
            i++;
            entry++;
        } while (i < state->deckCount);
    }
    return 0;
}

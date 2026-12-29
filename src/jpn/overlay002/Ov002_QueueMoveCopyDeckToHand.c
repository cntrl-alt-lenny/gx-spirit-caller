#include "../game/ov002_effect.h"
#include "game/card_ids.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_events.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_queue_moves.h"

/* A place of the move command: the player in bit 0, the area from bit 1, the value from bit 6. */
#define COPY_PLACE(side, area, value) \
    ((u16)(((u32)((value) << 22) >> 16) | ((side) | ((area) << 1))))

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
                Ov002EventDetail event;
                u32 handCount = DUEL.players[side].handCount;

                event.player = player;
                event.bit10 = 1;
                event.copy = copy;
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
                Ov002_RecordEvent(26, event.raw);
                return 1;
            }
            i++;
            entry++;
        } while (i < state->deckCount);
    }
    return 0;
}

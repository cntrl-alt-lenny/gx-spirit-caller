#include "game/ov002_command_ids.h"
#include "../game/ov002_field.h"

extern int Card_HasSameName(int first, int second);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_RecordEvent(int event, u32 details);

/* Removes from play the cards of that name in the deck and the Fusion Deck: every one with all,
 * else only the first one found. */
void Ov002_QueueRemoveFromPlayByDeckId(int player, int cardId, int all, int opposing) {
    Ov002CardWord *extraCard;
    int count;
    u32 i;
    u32 j;
    Ov002CardWord *deckCard;
    Ov002Player *row;

    count = 0;
    i = 0;
    if (i < DUEL.players[player & 1].deckCount) {
        row = &DUEL.players[player & 1];
        deckCard = row->deck;
        do {
            if (Card_HasSameName(deckCard->id, cardId)) {
                if (all == 0 && count != 0) {
                    break;
                }
                int flag = opposing ? 1 : 0;
                int command = (player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_FROM_PLAY;
                u32 copy = deckCard->player + (deckCard->index << 1);

                count++;
                Ov002_QueueCommand((u16)command, DECK, (u16)flag, (u16)copy);
            }
            deckCard++;
            i++;
        } while (i < row->deckCount);
    }
    j = 0;
    if (j < DUEL.players[player & 1].extraCount) {
        row = &DUEL.players[player & 1];
        extraCard = row->extra;
        do {
            if (Card_HasSameName(extraCard->id, cardId)) {
                if (all == 0 && count != 0) {
                    break;
                }
                int flag = opposing ? 1 : 0;
                int command = (player ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_REMOVE_FROM_PLAY;
                u32 copy = extraCard->player + (extraCard->index << 1);

                count++;
                Ov002_QueueCommand((u16)command, EXTRA_DECK, (u16)flag, (u16)copy);
            }
            extraCard++;
            j++;
        } while (j < row->extraCount);
    }
    if (count) {
        Ov002_RecordEvent(0x24, 0);
    }
}

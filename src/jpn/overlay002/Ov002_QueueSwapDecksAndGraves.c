#include "game/ov002_areas.h"
#include "game/ov002_command_ids.h"
#include "game/card_ids.h"

#include "../game/ov002_duel.h"

extern int Card_GetFrame(int id);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern void Ov002_QueueDeckShuffle(int player);

/* Swaps both players' decks and graves. First the Fusion monsters (frame 3) of each grave go to
 * the Fusion Deck, and marked Parasite Paracides leave each deck for the other player's. */
void Ov002_QueueSwapDecksAndGraves(void) {
    int i;
    int j;
    for (i = 0; i < 2; i++) {
        u32 n;
        Ov002CardWord *card;
        int from;
        Ov002Player *record;
        int player = (gOv002_Duel.turnPlayer ^ i) & 1;
        record = &gOv002_Duel.players[player];
        n = 0;
        if (n < record->graveCount) {
            card = record->grave;
            from = player | (GRAVE << 1);
            do {
                if (Card_GetFrame(card->id) == 3) {
                    Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
                            (u16)(from | (u16)((card->player + (card->index << 1)) << 6)),
                            (u16)(player | (EXTRA_DECK << 1) | 0x40), 0);
                }
                n++;
                card++;
            } while (n < record->graveCount);
        }
    }
    for (j = 0; j < 2; j++) {
        Ov002CardWord *card;
        int from;
        Ov002Player *record;
        int player;
        u32 n;
        player = gOv002_Duel.turnPlayer ^ j;
        record = &gOv002_Duel.players[player & 1];
        n = 0;
        if (n < record->deckCount) {
            card = record->deck;
            from = (player & 1) | (DECK << 1);
            do {
                if (card->id == PARASITE_PARACIDE &&
                        Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                                card->player + (card->index << 1))) {
                    Ov002_QueueCommand(DUEL_CMD_MOVE_COPY,
                            (u16)(from | (u16)((card->player + (card->index << 1)) << 6)),
                            (u16)(((1 - player) & 1) | (DECK << 1) | 0x40), 0);
                }
                n++;
                card++;
            } while (n < record->deckCount);
        }
    }
    Ov002_QueueCommand(DUEL_CMD_SWAP_DECKS_AND_GRAVES, 0, 0, 0);
    Ov002_QueueDeckShuffle(gOv002_Duel.turnPlayer);
    Ov002_QueueDeckShuffle(1 - gOv002_Duel.turnPlayer);
}

#include "../game/ov002_battle.h"

#define FRAME_FUSION 3

extern char gOv002_HandCounts[];      /* handCount of the first player */
extern int Card_IsToken(int id);
extern int Card_GetFrame(int id);
extern void Ov002_AddToExtraDeck(int player, const Ov002CardWord *card);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);

/* Adds a card to the end of the hand and returns the new count. An empty word gives 0, a token the
 * result of its test, and neither is added. A Fusion Monster goes to the Extra Deck of the player in
 * its word, with no result. */
int Ov002_AddToHand(int player, const Ov002CardWord *card) {
    /* One offset for both addresses keeps the original order of the loads. */
    int offset = PLAYER_OFFSET(player);
    Ov002Player *owner = (Ov002Player *)((char *)&DUEL + offset);
    u32 *handCount = (u32 *)(gOv002_HandCounts + offset);
    Ov002CardWord *end = owner->hand + *handCount;
    u32 id = card->id;

    if (id == 0) {
        return id;
    }
    {
        int isToken = Card_IsToken(id);

        if (isToken != 0) {
            return isToken;
        }
    }
    if (Card_GetFrame(card->id) == FRAME_FUSION) {
        Ov002_AddToExtraDeck(card->player, card);
    } else {
        Ov002_CopyCardWord(end, card);
        *handCount = *handCount + 1;
        return *handCount;
    }
}

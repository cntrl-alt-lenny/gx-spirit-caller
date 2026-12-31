#include "../game/ov002_battle.h"
#include "../game/ov002_card_search.h"

extern unsigned int Card_GetType(int id);

int Ov002_CountInHandByType(int player, int type) {
    int offset = PLAYER_OFFSET(player);
    unsigned int i;
    int count;

    i = count = 0;
    if (i < gOv002_Duel.players[player & 1].handCount) {
        Ov002CardWord *card;
        Ov002Player *row = (Ov002Player *)((char *)&DUEL + offset);
        card = row->hand;
        do {
            if (type == Card_GetType(card->id)) {
                count++;
            }
            i++;
            card++;
        } while (i < row->handCount);
    }
    return count;
}

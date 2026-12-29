#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetType(int id);

void Ov002_ListCardsForBookOfLife(int player, int unusedCard, int opposingGrave) {
    if (opposingGrave == 0) {
        unsigned int i = 0;
        Ov002CardWord *card;
        if (gOv002_Duel.players[player & 1].graveCount > i) {
            card = gOv002_Duel.players[player & 1].grave;
            do {
                if (Card_GetType(card->id) == 2 && Ov002_CanSpecialSummonFromGrave(player, player,
                        i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
                i++;
                card++;
            } while (i < gOv002_Duel.players[player & 1].graveCount);
        }
    } else {
        Ov002CardWord *card;
        Ov002Player *owner;
        int other = 1 - player;
        unsigned int i = 0;
        if (gOv002_Duel.players[other & 1].graveCount > i) {
            owner = &gOv002_Duel.players[other & 1];
            card = owner->grave;
            do {
                if (Card_IsMonster(card->id) != 0) {
                    Ov002_AddToCardList(other, GRAVE, i);
                }
                i++;
                card++;
            } while (i < owner->graveCount);
        }
    }
}

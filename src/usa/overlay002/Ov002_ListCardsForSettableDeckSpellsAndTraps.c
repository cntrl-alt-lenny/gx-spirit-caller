#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"

void Ov002_ListCardsForSettableDeckSpellsAndTraps(int player, int unused1, int unused2) {
    unsigned int i = 0;
    Ov002CardWord *p;
    if (gOv002_Duel.players[player & 1].deckCount > i) {
        p = gOv002_Duel.players[player & 1].deck;
        do {
            if (Card_IsMonster(p->id) == 0) {
                switch (p->id) {
                case SPIRIT_MESSAGE_I:
                case SPIRIT_MESSAGE_N:
                case SPIRIT_MESSAGE_A:
                case SPIRIT_MESSAGE_L:
                case THE_THIRD_SARCOPHAGUS:
                case THE_SECOND_SARCOPHAGUS:
                    break;
                default:
                    Ov002_AddToCardList(player, DECK, i);
                    break;
                }
            }
            i++;
            p++;
        } while (i < gOv002_Duel.players[player & 1].deckCount);
    }
}

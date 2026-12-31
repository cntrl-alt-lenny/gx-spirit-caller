#include "game/ov002_effect_cards.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"

void Ov002_ListCardsForKuribohOrWingedKuriboh(int a, int unused1, int unused2) {
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < gOv002_Duel.players[player].deckCount) {
        base = &gOv002_Duel.players[(u32)player];
        p = base->deck;
        do {
            if (p->id == KURIBOH || p->id == WINGED_KURIBOH) {
                Ov002_AddToCardList(a, DECK, i);
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}

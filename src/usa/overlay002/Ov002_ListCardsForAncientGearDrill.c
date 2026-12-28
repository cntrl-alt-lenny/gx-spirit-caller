#include "../game/ov002_chain.h"

enum { ICON_FIELD = 2 };

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_IsSpellTrapSetBlocked(int cardId);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForAncientGearDrill(int player, int unusedCard, int unusedFilter) {
    int side = player & 1;
    u32 i = 0;
    Ov002CardWord *card;
    Ov002Player *owner;
    if (i < gOv002_Duel.players[side].deckCount) {
        owner = &gOv002_Duel.players[(u32)side];
        card = owner->deck;
        do {
            int id = card->id;
            if (Card_GetType(id) == CARD_TYPE_SPELL && Ov002_IsSpellTrapSetBlocked(id) == 0) {
                if (Ov002_FindFreeSpellZone(player) >= 0 || Card_GetIcon(id) == ICON_FIELD)
                    Ov002_AddToCardList(player, DECK, i);
            }
            i++;
            card++;
        } while (i < owner->deckCount);
    }
}

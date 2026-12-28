#include "../game/ov002_chain.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_CanActivateEffect(Ov002Effect *effect, Ov002Effect *context);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Test each normal Trap in place of the resolving card, then restore ID 0x1935. */
void Ov002_ListCardsForActivatableGraveTraps(int player, int unusedCard, int unusedFilter) {
    unsigned char indices[80];
    Ov002Effect *previous;
    int i;
    int id;
    int count;
    Ov002CardWord *row;
    Ov002Player *base;
    count = 0;
    if (EFFECTS.current != 0)
        previous = EFFECTS.effect - 1;
    else
        previous = 0;
    i = 0;
    if (gOv002_Duel.players[player & 1].graveCount > i) {
        row = gOv002_Duel.players[player & 1].grave;
        base = &gOv002_Duel.players[player & 1];
        do {
            id = row[i].id;
            if (Card_GetType(id) == CARD_TYPE_TRAP && Card_GetIcon(id) == 0) {
                EFFECTS.effect->id = id;
                if (Ov002_CanActivateEffect(EFFECTS.effect, previous) != 0) {
                    indices[count++] = i;
                }
            }
            i++;
        } while (i < base->graveCount);
    }
    for (i = 0; i < count; i++) {
        Ov002_AddToCardList(player, GRAVE, indices[i]);
    }
    EFFECTS.effect->id = 0x1935;
}

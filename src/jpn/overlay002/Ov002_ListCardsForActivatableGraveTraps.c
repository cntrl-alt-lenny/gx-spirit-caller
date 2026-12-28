#include "../game/ov002_effect.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct State {
    unsigned char pad[0x484];
    int active;
    int pad488;
    Ov002Effect *card;
};
extern struct State gOv002_Chain;

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_CanActivateEffect(Ov002Effect *effect, Ov002Effect *context);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForActivatableGraveTraps(int player, int unused1, int unused2) {
    unsigned char indices[80];
    Ov002Effect *previous;
    int i;
    int id;
    int count;
    Ov002CardWord *row;
    Ov002Player *base;
    count = 0;
    if (gOv002_Chain.active != 0)
        previous = gOv002_Chain.card - 1;
    else
        previous = 0;
    i = 0;
    if (gOv002_Duel.players[player & 1].graveCount > i) {
        row = gOv002_Duel.players[player & 1].grave;
        base = &gOv002_Duel.players[player & 1];
        do {
            id = row[i].id;
            if (Card_GetType(id) == 0x17 && Card_GetIcon(id) == 0) {
                gOv002_Chain.card->id = id;
                if (Ov002_CanActivateEffect(gOv002_Chain.card, previous) != 0) {
                    indices[count++] = i;
                }
            }
            i++;
        } while (i < base->graveCount);
    }
    for (i = 0; i < count; i++) {
        Ov002_AddToCardList(player, GRAVE, indices[i]);
    }
    gOv002_Chain.card->id = 0x1935;
}

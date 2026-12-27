#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct State {
    unsigned char pad[0x484];
    int active;
    int pad488;
    unsigned short *card;
};
extern struct State data_ov002_022ce1a8;

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_CanActivateEffect(void *effect, void *context);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForActivatableGraveTraps(int player, int unused1, int unused2) {
    unsigned char indices[80];
    void *previous;
    int i;
    int id;
    int count;
    Ov002CardWord *row;
    Ov002Player *base;
    count = 0;
    if (data_ov002_022ce1a8.active != 0)
        previous = (char *)data_ov002_022ce1a8.card - 0x18;
    else
        previous = 0;
    i = 0;
    if (data_ov002_022cf08c.players[player & 1].graveCount > i) {
        row = data_ov002_022cf08c.players[player & 1].grave;
        base = &data_ov002_022cf08c.players[player & 1];
        do {
            id = row[i].id;
            if (Card_GetType(id) == 0x17 && Card_GetIcon(id) == 0) {
                *data_ov002_022ce1a8.card = id;
                if (Ov002_CanActivateEffect(data_ov002_022ce1a8.card, previous) != 0) {
                    indices[count++] = i;
                }
            }
            i++;
        } while (i < base->graveCount);
    }
    for (i = 0; i < count; i++) {
        Ov002_AddToCardList(player, GRAVE, indices[i]);
    }
    *data_ov002_022ce1a8.card = 0x1935;
}

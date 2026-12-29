#include "../game/scene2d.h"
#include "../game/spirit_tables.h"

extern int Duelist_GetPerson(int duelist);
extern void Card_GiveWithData(int card, int count);

void Spirit_Obtain(int duelist) {
    int index = Duelist_GetPerson(duelist) - 68;
    gSave.anySpirit |= 1 << index;
    Card_GiveWithData(gSpiritCardIds[index], 1);
}

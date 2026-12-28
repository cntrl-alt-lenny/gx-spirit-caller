#include "../game/scene2d.h"

extern int Duelist_GetPerson(int duelist);
extern void Card_GiveWithData(int card, int count);
extern const unsigned short gSpiritCardIds[];

void Spirit_Obtain(int duelist) {
    int index = Duelist_GetPerson(duelist) - 68;
    gSave.anySpirit |= 1 << index;
    Card_GiveWithData(gSpiritCardIds[index], 1);
}

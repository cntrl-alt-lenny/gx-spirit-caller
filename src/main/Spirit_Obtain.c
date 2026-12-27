#include "game/scene2d.h"

extern int Duelist_GetPerson(int duelist);
extern void Card_GiveWithData(int card, int count);
extern const unsigned short data_020b5a42[];

void Spirit_Obtain(int duelist) {
    int index = Duelist_GetPerson(duelist) - 68;
    gSave.anySpirit |= 1 << index;
    Card_GiveWithData(data_020b5a42[index], 1);
}

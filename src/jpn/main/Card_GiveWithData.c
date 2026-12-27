#include "../game/scene2d.h"

extern void Card_Give(int id, int count);

void Card_GiveWithData(int card, int count) {
    CardData_Load(gSave.language);
    Card_Give(card, count);
    CardData_Free();
}

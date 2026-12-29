#include "../game/card_properties.h"
#include "../game/scene2d.h"

void Card_GiveWithData(int card, int count) {
    CardData_Load(gSave.language);
    Card_Give(card, count);
    CardData_Free();
}

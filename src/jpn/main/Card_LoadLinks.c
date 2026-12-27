#include "../game/card_data.h"
#include "../game/scene2d.h"

extern char data_020c6994[];

void Card_LoadLinks(void) {
    gCardData.cards->links = File_Load(data_020c6994, 4, 0);
}

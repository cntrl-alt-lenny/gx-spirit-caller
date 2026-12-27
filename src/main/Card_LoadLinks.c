#include "game/card_data.h"
#include "game/scene2d.h"

extern char data_020c6a74[];

void Card_LoadLinks(void) {
    gCardData.cards->links = File_Load(data_020c6a74, 4, 0);
}

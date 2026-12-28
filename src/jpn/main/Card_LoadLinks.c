#include "../game/card_data.h"
#include "../game/scene2d.h"

extern char gCardLinkPath[];

void Card_LoadLinks(void) {
    gCardData.cards->links = File_Load(gCardLinkPath, 4, 0);
}

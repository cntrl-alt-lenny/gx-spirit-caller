#include "../game/card_file_data.h"
#include "../game/card_data.h"
#include "../game/scene2d.h"

void Card_LoadLinks(void) {
    gCardData.cards->links = File_Load(gCardLinkPath, 4, 0);
}

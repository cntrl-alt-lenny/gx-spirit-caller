#include "../game/card_properties.h"
#include "../game/card_tests.h"
#include "../game/card_tables.h"

#include "../game/card_files.h"
#include "../game/scene2d.h"

int Scene_RunGetAllCards(void) {
    CardFiles cardWork;
    int i;
    int count;

    CardData_SetWork(&cardWork);
    CardData_Load(-1);
    count = gCardTableLength;
    for (i = 1; i < count; i++) {
        unsigned int card = Card_GetId(i);

        if (Card_IsToken(card) == 0) {
            Card_Give(card, 1);
        }
    }
    CardData_Free();
    return 1;
}

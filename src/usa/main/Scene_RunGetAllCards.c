#include "../game/card_tables.h"

#include "game/card_files.h"
#include "../game/scene2d.h"

extern unsigned int Card_GetId(int index);
extern int Card_IsToken(int id);
extern void Card_Give(int id, int count);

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

#include "../game/card_properties.h"
#include "../game/scene2d.h"

extern char gCardPasswordPricePath[];

int Card_GetPasswordPrice(int card) {
    unsigned short *prices = File_Load(gCardPasswordPricePath, 4, 0);
    int index = Card_GetIndex(card);
    unsigned short price = prices[index];

    if (prices != 0) {
        Memory_FreeBlock(prices);
    }
    return price;
}

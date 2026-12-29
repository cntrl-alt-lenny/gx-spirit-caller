#include "../game/card_properties.h"
#include "../game/ov010_core.h"

/*
 * CardText_Init  sets main's card page up
 * CardText_SetCard  chooses the card
 * Card_LoadTexture128  loads its picture
 */

/* Starts main's page with the text of a card and unpacks the picture of the card. */
int Ov010_ShowCard(int card) {
    void *file;

    CardText_Init(LAYER_BG1, LAYER_BG2);
    CardText_SetVisible(1);
    CardText_SetCard(card);
    file = Card_LoadTexture128(card);
    Ov010_UnpackCardPicture(OBJ_TILES, file);
    Memory_FreeBlock(file);
    return 1;
}

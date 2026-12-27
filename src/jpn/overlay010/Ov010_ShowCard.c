#include "../game/ov010_core.h"

extern void CardText_Init(int background, int foreground);     /* sets main's card page up */
extern void CardText_SetCard(int id);                   /* chooses the card */
extern void *Card_LoadTexture128(int id);                  /* loads its picture */

/* Starts main's page with the text of a card and unpacks the picture of the card. */
int Ov010_ShowCard(int card) {
    void *file;

    CardText_Init(LAYER_BG1, LAYER_BG2);
    CardText_SetVisible(1);
    CardText_SetCard(card);
    file = Card_LoadTexture128(card);
    Ov010_UnpackCardPicture(OBJ_TILES, file);
    Task_InvokeLocked(file);
    return 1;
}

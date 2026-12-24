#include "../game/ov010_core.h"

extern void func_0202c8f4(int layer1, int layer2);     /* sets main's card page up */
extern void func_0202cc50(int card);                   /* chooses the card */
extern void *func_0202bf3c(int card);                  /* loads its picture */

/* Starts main's page with the text of a card and unpacks the picture of the card. */
int Ov010_ShowCard(int card) {
    void *file;

    func_0202c8f4(LAYER_BG1, LAYER_BG2);
    func_0202c96c(1);
    func_0202cc50(card);
    file = func_0202bf3c(card);
    Ov010_UnpackCardPicture(OBJ_TILES, file);
    Task_InvokeLocked(file);
    return 1;
}

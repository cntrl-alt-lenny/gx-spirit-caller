/* USA: cardModelFiles is at 0x022112d8, 0x260 bytes earlier than in EUR. */
#include "ov004_card.h"

int Ov004_CloseTrade(void) {
    func_02021b58();
    Ov004_FreeCardModel(gOv004_Scene.cardModelFiles);
    Ov004_FreeSprites(&gOv004_Scene.sprites);
    Ov004_DarkenTradeRow(0);
    return 1;
}

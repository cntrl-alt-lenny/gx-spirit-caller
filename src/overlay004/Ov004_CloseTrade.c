#include "ov004_card.h"

int Ov004_CloseTrade(void) {
    func_02021bac();
    Ov004_FreeCardModel(gOv004_Scene.cardModelFiles);
    Ov004_FreeSprites(&gOv004_Scene.sprites);
    Ov004_DarkenTradeRow(0);
    return 1;
}

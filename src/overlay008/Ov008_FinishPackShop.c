#include "game/ov008_core.h"

/* Last step: writes the packs into the saved game and frees everything. Two titles can be won here,
 * and when the player has bought the last pack, new ones are delivered at once. */
int Ov008_FinishPackShop(void) {
    int soldOut = 1;
    int complete;
    Pack *pack;
    int i;

    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    Ov008_FreeInfo();
    Ov008_FreeSprites(&gOv008_Shop.spriteSets[SPRITES_BUTTONS]);
    func_0202c1ac();
    func_0202af40();
    func_0202c3c8();

    complete = 0;
    pack = gOv008_Shop.packs;
    for (i = 0; i < PACKS; i++) {
        if (gOv008_Shop.packsOnSale & (1 << i)) {
            data_02104f4c.packs[i].stock = pack->stock;
            data_02104f4c.packs[i].rarities[0] = pack->rarities[0];
            data_02104f4c.packs[i].rarities[1] = pack->rarities[1];
            data_02104f4c.packs[i].rarities[2] = pack->rarities[2];
            data_02104f4c.packs[i].rarities[3] = pack->rarities[3];
            data_02104f4c.packs[i].luck = pack->luck;
            data_02104f4c.packs[i].percent = pack->percent;
            if (pack->stock != 0) {
                soldOut = 0;
            }
            if (pack->percent >= 100) {
                complete++;
            }
            pack++;
        }
    }

    if (soldOut && gOv008_Shop.hadStock) {
        data_02104f4c.timesSoldOut++;
        if (data_02104f4c.timesSoldOut >= 10) {
            PlayerTitle_Unlock(0);
        }
        func_02009dec();
        func_02009e9c();
    }
    if (complete >= PACKS / 2) {
        PlayerTitle_Unlock(1);
    }

    func_0208e2f4(&REG_DB_BLDCNT, 0, 0);
    REG_DB_WINOUT &= ~WINOUT_OBJ_MASK;
    REG_DB_WINOUT &= ~WINOUT_OUTSIDE_MASK;
    REG_DB_DISPCNT &= ~WINDOWS_MASK;
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    func_02001ba4();
    func_02006918();
    return 1;
}

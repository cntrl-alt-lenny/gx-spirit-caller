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
    GameText_Free();
    CardData_Free();
    PackText_Free();

    complete = 0;
    pack = gOv008_Shop.packs;
    for (i = 0; i < PACKS; i++) {
        if (gOv008_Shop.packsOnSale & (1 << i)) {
            gSave.packs[i].stock = pack->stock;
            gSave.packs[i].rarities[0] = pack->rarities[0];
            gSave.packs[i].rarities[1] = pack->rarities[1];
            gSave.packs[i].rarities[2] = pack->rarities[2];
            gSave.packs[i].rarities[3] = pack->rarities[3];
            gSave.packs[i].luck = pack->luck;
            gSave.packs[i].percent = pack->percent;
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
        gSave.timesSoldOut++;
        if (gSave.timesSoldOut >= 10) {
            PlayerTitle_Unlock(0);
        }
        PackShop_PlanDelivery();
        PackShop_TakeDelivery();
    }
    if (complete >= PACKS / 2) {
        PlayerTitle_Unlock(1);
    }

    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, 0, 0);
    REG_DB_WINOUT &= ~WINOUT_OBJ_MASK;
    REG_DB_WINOUT &= ~WINOUT_OUTSIDE_MASK;
    REG_DB_DISPCNT &= ~WINDOWS_MASK;
    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, 0);
    Text_FreeFonts();
    Memory_FreeGroups();
    return 1;
}

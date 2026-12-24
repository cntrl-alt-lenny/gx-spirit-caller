#include "game/ov008_core.h"

/* Defined here, because the original loads its address twice below. mwccarm does that only in the
 * file that defines it. */
PackShop gOv008_Shop = {0};

/* First step, in two frames: loads the texts, the packs and the graphics of the upper screen, then
 * sets the first page up. */
int Ov008_InitPackShop(void) {
    int i;

    if (data_021040ac.part == 0) {
        u16 seed;

        MIi_CpuClearFast(0, &gOv008_Shop, sizeof(PackShop));
        seed = data_021040ac.frame;
        gOv008_Shop.random = seed;
        func_02005bfc(ENGINE_MAIN | ENGINE_SUB);
        func_02005ee0();
        func_02001a34(0x24);
        func_02001d68(data_02104f4c.language);
        func_0202adf8(gOv008_Shop.gameText);
        func_0202ae1c(data_02104f4c.language);
        func_0202c070(data_02104f4c.language);
        func_0202c24c(gOv008_Shop.packText);
        func_0202c270(data_02104f4c.language);
        if (func_0201a4dc() == 1) {
            gOv008_Shop.fromTome = 1;
        }
        if (data_02104f4c.unk90c != 0) {
            for (i = 0; i < PACKS; i++) {
                if (data_02104f4c.packs[i].state != PACK_NOT_ON_SALE
                        && data_02104f4c.packs[i].stock != 0) {
                    break;
                }
            }
            if (i >= PACKS) {
                func_02009dec();
                func_02009e9c();
            }
        }
        Ov008_FindPacksOnSale();
        Ov008_LoadPacks();
        Ov008_InitScreens();
        Ov008_InitInfo();
        data_021040ac.part = data_021040ac.part + 1;
        return 0;
    } else {
        Ov008_InitPackList();
        Ov008_InitCopiesPage(1);
        return 1;
    }
}

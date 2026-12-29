#include "../game/ov008_core.h"

/* Defined here, because the original loads its address twice below. mwccarm does that only in the
 * file that defines it. */
PackShop gOv008_Shop = {0};

/* First step, in two frames: loads the texts, the packs and the graphics of the upper screen, then
 * sets the first page up. */
int Ov008_InitPackShop(void) {
    int i;

    if (gSharedState.part == 0) {
        u16 seed;

        MIi_CpuClearFast(0, &gOv008_Shop, sizeof(PackShop));
        seed = gSharedState.frame;
        gOv008_Shop.random = seed;
        SpriteList_Create(ENGINE_MAIN | ENGINE_SUB);
        Touch_Init();
        Text_LoadHalfWidthFonts(0x24);
        Text_SetWidthModeForLanguage(gSave.language);
        CardData_SetWork(&gOv008_Shop.gameText);
        CardData_Load(gSave.language);
        GameText_Load(gSave.language);
        PackText_SetWork(&gOv008_Shop.packText);
        PackText_Load(gSave.language);
        if (Store_GetClerk() == 1) {
            gOv008_Shop.fromTome = 1;
        }
        if (gSave.system.staysUp != 0) {       /* new stock when all packs are sold out */
            for (i = 0; i < PACKS; i++) {
                if (gSave.packs[i].state != PACK_NOT_ON_SALE
                        && gSave.packs[i].stock != 0) {
                    break;
                }
            }
            if (i >= PACKS) {
                PackShop_PlanDelivery();
                PackShop_TakeDelivery();
            }
        }
        Ov008_FindPacksOnSale();
        Ov008_LoadPacks();
        Ov008_InitScreens();
        Ov008_InitInfo();
        gSharedState.part = gSharedState.part + 1;
        return 0;
    } else {
        Ov008_InitPackList();
        Ov008_InitCopiesPage(1);
        return 1;
    }
}

#include "ov004_card.h"

int Ov004_CloseNewCard(void) {
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG2 | PLANE_BG3 | PLANE_OBJ, -16);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, 0);
    Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_SAVING), DIALOG_AT_ONCE);
    Save_Write();
    Ov004_CloseDialog(&gOv004_Dialog);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -16);
    REG_DB_BLDCNT = 0;
    Script_ClearSharedObjects();
    Ov004_FreeCardModel(gOv004_Scene.cardModelFiles);
    Ov004_FreeSprites(&gOv004_Scene.sprites);
    return 1;
}

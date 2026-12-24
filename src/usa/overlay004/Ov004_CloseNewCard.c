/* USA: cardModelFiles is at 0x022112d8, 0x260 bytes earlier than in EUR. */
#include "ov004_card.h"

int Ov004_CloseNewCard(void) {
    func_0208e2f4(&REG_DB_BLDCNT, PLANE_BG2 | PLANE_BG3 | PLANE_OBJ, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_SAVING), DIALOG_AT_ONCE);
    Save_Write();
    Ov004_CloseDialog(&gOv004_Dialog);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    REG_DB_BLDCNT = 0;
    func_02021b58();
    Ov004_FreeCardModel(gOv004_Scene.cardModelFiles);
    Ov004_FreeSprites(&gOv004_Scene.sprites);
    return 1;
}

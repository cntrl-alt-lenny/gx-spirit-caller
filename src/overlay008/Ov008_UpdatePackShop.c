#include "game/ov008_core.h"

/* Second step: one frame of the scene, with the pages in STEP_... and, at the start and the end,
 * the loading and the way out. Returns 1 when the player has left. */
int Ov008_UpdatePackShop(void) {
    int done = 0;
    void (*draw)(void) = 0;
    int i;

    Ov008_Rand();
    switch (gOv008_Shop.step) {
    case STEP_LOAD:
        gOv008_Shop.timer += 2;
        if (gOv008_Shop.timer == 4) {
            Ov008_ShowPackInfo(1);
            Ov008_LoadGraphics();
            gOv008_Shop.timer = 0;
            gOv008_Shop.step = STEP_TURN_ON;
        }
        break;
    case STEP_TURN_ON:
        draw = Ov008_DrawPackList;
        if (gOv008_Shop.timer >= 16) {
            gOv008_Shop.step = STEP_PACK_LIST;
        }
        if (gOv008_Shop.timer == 2) {
            REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK)
                | PLANES(PLANE_BG0 | PLANE_BG1 | PLANE_BG2 | PLANE_BG3);
            REG_DB_DISPCNT = (REG_DB_DISPCNT & ~PLANES_MASK)
                | PLANES(PLANE_BG2 | PLANE_BG3 | PLANE_OBJ);
        }
        gOv008_Shop.timer += 2;
        Ov008_UpdatePackInfo(0);
        break;
    case STEP_PACK_LIST:
        switch (Ov008_UpdatePackList()) {
        case LIST_OPEN_COPIES:
            gOv008_Shop.step = STEP_OPEN_COPIES;
            break;
        case LIST_LEAVE:
            gOv008_Shop.timer = 0;
            gOv008_Shop.step = STEP_LEAVE;
            Script_SetSharedValue(SHARED_FLAGS, Script_GetSharedValue(SHARED_FLAGS) | SHARED_FLAG_END);
            break;
        case LIST_BUY:
            gOv008_Shop.step = STEP_PAY;
            break;
        }
        draw = Ov008_DrawPackList;
        break;
    case STEP_OPEN_COPIES:
        Ov008_InitCopiesPage(0);
        gOv008_Shop.step = STEP_COPIES;
        draw = Ov008_DrawFrame;
        break;
    case STEP_COPIES:
        switch (Ov008_UpdateCopiesPage()) {
        case COPIES_BACK:
            gOv008_Shop.step = STEP_BACK_TO_LIST;
            break;
        case COPIES_BUY:
            gOv008_Shop.step = STEP_PAY;
            break;
        }
        draw = Ov008_DrawCopiesPage;
        break;
    case STEP_BACK_TO_LIST:
        gOv008_Shop.step = STEP_PACK_LIST;
        draw = Ov008_DrawFrame;
        break;
    case STEP_PAY:
        Ov008_InitOpeningPage();
        Ov008_ShowPackInfo(0);
        gOv008_Shop.step = STEP_OPENING;
        draw = Ov008_DrawOpeningPage;
        break;
    case STEP_OPENING:
        if (Ov008_UpdateOpeningPage() == 1) {
            gOv008_Shop.step = STEP_CLOSE_OPENING;
        }
        draw = Ov008_DrawOpeningPage;
        break;
    case STEP_CLOSE_OPENING:
        Ov008_FinishOpeningPage();
        gOv008_Info.pack = gOv008_Shop.packs[0].id;
        gOv008_Shop.step = STEP_LIST_AGAIN;
        draw = Ov008_DrawFrame;
        MIi_CpuClearFast(0, G2_GetBG1ScrPtr(), MAP_AT(0, 24) * sizeof(u16));
        MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), MAP_AT(0, 24) * sizeof(u16));
        Ov008_ShowPackInfo(1);
        break;
    case STEP_LIST_AGAIN:
        for (i = 0; i < (gOv008_Shop.packCount > COLUMNS ? COLUMNS + 1 : gOv008_Shop.packCount);
                i++) {
            Ov008_LoadPackPicture(i, i);
        }
        Ov008_InitPackList();
        Ov008_InitCopiesPage(1);
        Ov008_RemoveBoughtCopies();
        gOv008_Shop.step = STEP_PACK_LIST;
        draw = Ov008_DrawFrame;
        break;
    case STEP_LEAVE:
        draw = Ov008_DrawPackList;
        if (gOv008_Shop.timer > 16) {
            gOv008_Shop.step = STEP_PACK_LIST;
            done = 1;
        }
        gOv008_Shop.timer++;
        break;
    }

    ScriptPlayer_Update();
    Object3d_Update();
    if (draw != 0) {
        draw();
    }
    Ov008_DrawCardText();
    ScriptPlayer_Draw();
    Object3d_Draw();
    REG_SWAP_BUFFERS = 1;
    gOv008_Shop.buttonsDown = 0;
    if (done) {
        GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, -16);
        GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -16);
    }
    return done;
}

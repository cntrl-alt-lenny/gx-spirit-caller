#include "game/ov004_card_work.h"
#include "game/ov004_core.h"
#include "game/ov004_wifi_scene.h"
#include "game/card_files.h"
#include "ov004_wifi_task.h"

/* The way back from a duel, from deck construction and from the entry of a name leads here too. */
int Ov004_OpenWifiScene(void) {
    ConnectScene *scene = &gOv004_Scene;

    MI_CpuFill8(scene, 0, sizeof(ConnectScene));
    scene->isWifi = 1;
    scene->fade = 16;
    GXx_SetMasterBrightness_((u16 *)&REG_MASTER_BRIGHT, -scene->fade);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -scene->fade);
    G2x_SetBlendAlpha_(&REG_BLDCNT, PLANE_BG0, PLANES_AND_BACKDROP, 16, 0);
    REG_DB_BLDCNT = 0;
    REG_POWCNT1 |= LCD_SWAP;
    Screen_Reset();
    GX_SetBankForLCDC(VRAM_ALL_BANKS);
    MIi_CpuClearFast(0, ALL_VRAM, ALL_VRAM_SIZE);
    GX_DisableBankForLCDC();
    MIi_CpuClearFast(OAM_HIDDEN, MAIN_OAM, OAM_SIZE);
    MIi_CpuClearFast(OAM_HIDDEN, SUB_OAM, OAM_SIZE);
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    REG_DISPCNT &= ~WINDOWS_MASK;
    REG_DB_DISPCNT &= ~WINDOWS_MASK;
    GX_SetGraphicsMode(1, 0, 0);
    Text_LoadFontsTo(4, gOv004_FontMemory, FONT_MEMORY_SIZE);
    Text_SetWidthModeForLanguage(gSave.language);
    CardData_SetWork(&gOv004_CardDataWork);
    Ov004_OpenUpperScreen();
    GX_SetBankForSubBG(VRAM_C);
    GX_SetBankForSubOBJ(VRAM_D);
    GX_SetBankForSubBGExtPltt(VRAM_H);
    GX_SetBankForSubOBJExtPltt(VRAM_I);
    GXS_SetGraphicsMode(0);
    REG_DB_DISPCNT = (REG_DB_DISPCNT & ~SPRITE_MAPPING_MASK) | SPRITE_MAPPING_1D_128K;
    Layer_SetSpriteMapping(LAYER_DB_OBJ, 2);
    SetPlanes(&REG_DB_DISPCNT, PLANE_OBJ, 1);
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    Sprite_DoNothing();
    SpriteList_Create(ENGINE_MAIN);
    SpriteList_Create(ENGINE_SUB);
    Save_ReadFriends(gOv004_Scene.friends);
    VBlank_SetCallback(Ov004_PulseDialogColour);
    Ov004_LoadDialog(&gOv004_Dialog);
    Wifi_StartLinkTask();
    Ov004_CreateWifiTask();
    scene->screen = SCREEN_MENU;
    scene->nextScreen = SCREEN_MENU;
    Ov004_OpenSearch();
    G2x_SetPlaneBrightness(&REG_DB_BLDCNT, PLANE_BG2 | PLANE_BG3 | PLANE_OBJ, -16);
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, 0);
    switch (Wireless_GetActivity()) {
    case LINK_NOTHING:
        gSharedState.opponentFriend = -1;
        break;
    case LINK_DUEL:
    case LINK_MATCH:
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_SAVING), DIALOG_AT_ONCE);
        {
            int friend = gSharedState.opponentFriend;

            if (friend >= 0) {
                switch (gSharedState.duelResult) {
                case DUEL_WON:
                    scene->friends[friend].wins++;
                    break;
                case DUEL_LOST:
                    scene->friends[friend].losses++;
                    break;
                case DUEL_DRAWN:
                    scene->friends[friend].draws++;
                    break;
                }
                Save_WriteFriends(scene->friends);
            }
        }
        if (Link_GetKind() == LINK_KIND_WIFI && gSharedState.opponentFriend < 0) {
            gSave.wifiExperience += gSharedState_DepositBase.wifiExperience;
            gSave.experience += gSharedState_DepositBase.experience;
            gSave.points += gSharedState_DepositBase.points;
            gSharedState_DepositBase.wifiExperience = 0;
            gSharedState_DepositBase.experience = 0;
            gSharedState_DepositBase.points = 0;
        }
        Save_Write();
        Ov004_CloseDialog(&gOv004_Dialog);
        break;
    case LINK_TRADE:
    case LINK_NEW_NAME:
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_SAVING), DIALOG_AT_ONCE);
        Save_Write();
        Ov004_CloseDialog(&gOv004_Dialog);
        break;
    case LINK_SEND_RECIPE:
    case LINK_RECEIVE_RECIPE:
        break;
    }
    GXx_SetMasterBrightness_((u16 *)&REG_DB_MASTER_BRIGHT, -scene->fade);
    REG_DB_BLDCNT = 0;
    if (Link_IsConnected() != 0) {
        if (gSharedState.opponentFriend >= 0) {
            scene->screen = SCREEN_FRIEND_MENU;
            scene->nextScreen = SCREEN_FRIEND_MENU;
            Ov004_OpenFriendMenu();
            if (Ov004_IsMatchRunning() != 0) {
                scene->step = STEP_FRIEND_NEXT_DUEL;
            }
        } else if (Ov004_IsMatchRunning() != 0) {
            scene->step = STEP_SEARCH_WAIT;
            Ov004_OpenPanel(PLAYER_SELF);
        } else {
            Wifi_ResetMatch(Wifi_GetSession());
        }
    } else if (gSharedState.duelResult == 0) {
        int link = Wireless_GetActivity();

        switch (link) {
        case LINK_DUEL:
        case LINK_MATCH:
            Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_ERROR),
                             DIALOG_OK | DIALOG_SECOND_LOOK);
            break;
        }
    }
    return 1;
}

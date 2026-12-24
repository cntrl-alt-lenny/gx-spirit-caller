/* USA: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "ov004_wifi_task.h"
#include <runtime/intrinsics.h>

#define DUEL_DEPOSIT 100

extern const char gOv004_OpponentName[4];       /* a sign of the font; strangers have no name */
extern int Ov006_RunWifiDeckEditScene(void);           /* deck construction */
extern int Ov023_RunNameEntryScene(void);

static inline u32 Deposit(u32 amount) {
    return amount >= DUEL_DEPOSIT ? DUEL_DEPOSIT : amount;
}

/* Before a duel with a stranger up to 100 of the experience and the points are taken away and saved
 * so: they come back after the duel, and whoever turns the console off loses them. */
int Ov004_CloseWifiScene(void) {
    ConnectScene *scene = &gOv004_Scene;

    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, 0);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, 0);
    func_0208e2f4(&REG_BLDCNT, 0x3f, -16);
    func_0208e2f4(&REG_DB_BLDCNT, 0x3f, -16);
    if (gOv004_Scene.friendsChanged ||
        (scene->nextScreen == SCREEN_DUEL && scene->lastScreen == SCREEN_MENU)) {
        SetPlanes(&REG_DB_DISPCNT, PLANE_BG2 | PLANE_OBJ, 0);
        func_0208e2f4(&REG_DB_BLDCNT, PLANE_BG2 | PLANE_BG3 | PLANE_OBJ, -16);
        Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_SAVING), DIALOG_AT_ONCE);
        if (scene->nextScreen == SCREEN_DUEL && scene->lastScreen == SCREEN_MENU) {
            gSharedState.wifiExperience = Deposit(gSave.wifiExperience);
            gSharedState.experience = Deposit(gSave.experience);
            gSharedState.points = Deposit(gSave.points);
            gSave.wifiExperience -= gSharedState.wifiExperience;
            gSave.experience -= gSharedState.experience;
            gSave.points -= gSharedState.points;
            Save_Write();
        }
        if (scene->friendsChanged) {
            Ov004_MergeFriends(0);
            Save_WriteFriends(scene->friends);
            scene->friendsChanged = 0;
        }
        Ov004_CloseDialog(&gOv004_Dialog);
        func_0208e2f4(&REG_DB_BLDCNT, 0x3f, -16);
    }
    VBlank_SetCallback(0);
    Ov004_HideDialog(&gOv004_Dialog);
    Memory_FreeGroups();
    MIi_CpuClearFast(0, BG_PALETTE(0), PALETTES_SIZE);
    MIi_CpuClearFast(0, DB_BG_PALETTE(0), PALETTES_SIZE);
    gSharedState.opponentFriend = -1;
    switch (scene->nextScreen) {
    case SCREEN_DUEL:
        gSharedState.opponentFriend = Ov004_FindFriend(&scene->opponent);
        gSharedState.unkb84 = gSharedState.random % 18;
        gSharedState.duelType = Wireless_GetActivity() == LINK_MATCH;
        gSharedState.duelResult = 0;
        if (scene->lastScreen == SCREEN_MENU) {
            int opponent;

            gSharedState.opponentFriend = -1;
            opponent = 1 - gSharedState.player;
            gSharedState.deckNameLanguages[opponent] = 0;
            __memcpy(gSharedState.deckNames[opponent], gOv004_OpponentName, 3);
        }
        Scene_SetFunction(Duel_RunScene);
        return 0;
    case SCREEN_DECK:
        Overlay_Request(5, 6, Ov006_RunWifiDeckEditScene);
        Wireless_SetActivity(LINK_TRADE);
        return 0;
    case SCREEN_NAME:
        Overlay_Request(5, 23, Ov023_RunNameEntryScene);
        Wireless_SetActivity(LINK_NEW_NAME);
        return 0;
    default:
        Wireless_SetActivity(LINK_NOTHING);
        return Scene_ReturnToPrevious() == 0;
    }
}

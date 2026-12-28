#include "../game/ov004_core.h"

/* From looking for other consoles to waiting for them, or back. */
void Ov004_SwitchConsolesWaiting(void) {
    ListRow row;
    ConnectScene *scene = &gOv004_Scene;

    if (Wireless_GetState() == WIRELESS_WAITING) {
        Wireless_StartSearch();
        scene->step = STEP_LOOK;
    } else {
        row.kind = ROW_FREE;
        gSharedState.nameLanguages[0] = gSave.nameLanguage;
        row.language = gSharedState.nameLanguages[0];
        strcpy(gSharedState_PlayerNames[0], gSave_Name);
        strcpy((char *)row.name.text, gSharedState_PlayerNames[0]);
        row.looks = gSave.looks;
        Wh_SetGameInfo(&row, 1);
        Wireless_BecomeParent();
        scene->isOpponentKnown = 0;
        scene->unk7c = 0;
        scene->answer = ANSWER_NONE;
        scene->step = STEP_WAIT;
    }
    PLAY_SOUND(SOUND_DECIDE);
}

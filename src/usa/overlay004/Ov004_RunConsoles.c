#include "../game/ov004_core.h"

int Ov004_RunConsoles(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (scene->step == STEP_RESTART) {
        Wireless_ClearReceived();
    }
    if (Ov004_ReadConsolesPacket() == 0 && Wireless_IsBusy() == 0) {
        switch (scene->step) {
        case STEP_RESTART:
            Ov004_ShowConsolesStatus(STATUS_NONE);
            if (scene->transition == 0 && scene->isLeaving == 0) {
                Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_DISCONNECTED),
                                 DIALOG_OK | DIALOG_SECOND_LOOK);
                scene->transition = 1;
            }
            scene->isLeaving = 0;
            Ov004_RestartSearch();
            break;
        case STEP_LOOK:
            switch (Wireless_GetState()) {
            case WIRELESS_OFF:
                if (++scene->retryTimer >= 8) {
                    scene->retryTimer = 0;
                    Wireless_Init();
                }
                break;
            case WIRELESS_IDLE:
                scene->step = STEP_RESTART;
                scene->transition = 0;
                break;
            case WIRELESS_LOOKING:
                Ov004_ReadConsoles();
                break;
            }
            if (Wireless_CountParents() != 0) {
                Ov004_ShowConsolesStatus(STATUS_SELECT);
            } else {
                Ov004_ShowConsolesStatus(STATUS_SEARCHING);
            }
            break;
        case STEP_WAIT:
            switch (Wireless_GetState()) {
            case WIRELESS_WAITING:
                Ov004_UpdateConsolesWaiting();
                Ov004_ShowConsolesStatus(STATUS_WAITING);
                break;
            case WIRELESS_JOINED:
                Ov004_SendPlayerData(PACKET_PLAYER);
                ++scene->step;
                break;
            case WIRELESS_OFF:
            case WIRELESS_IDLE:
            case WIRELESS_LOOKING:
                scene->step = STEP_RESTART;
                scene->transition = 0;
                break;
            }
            break;
        case STEP_REQUEST:
            switch (Wireless_GetState()) {
            case WIRELESS_WAITING:
                Ov004_UpdateConsolesWaiting();
                break;
            case WIRELESS_JOINED:
                switch (scene->answer) {
                case ANSWER_YES:
                    scene->nextScreen = SCREEN_MENU;
                    ++scene->step;
                    break;
                case ANSWER_NO:
                    scene->step = STEP_RESTART;
                    scene->transition = 0;
                    break;
                }
                Ov004_ShowConsolesStatus(STATUS_ASKED);
                break;
            case WIRELESS_OFF:
            case WIRELESS_IDLE:
            case WIRELESS_LOOKING:
                scene->step = STEP_RESTART;
                scene->transition = 0;
                break;
            }
            break;
        }
    }
    Ov004_UpdateDialog(&gOv004_Dialog);
    Ov004_DrawSignalAndLinkAnimations();
    Ov004_DrawConsoles();
    Ov004_DrawDialogButtons(&gOv004_Dialog);
    Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 0, 0, 2, 31);
    Ov004_DrawConsolesButton();
    Ov004_DrawSprite(&scene->sprites, ENGINE_SUB, 228, 3, 2, scene->isReturnPressed);
    Ov004_PulsePalette(DB_OBJ_PALETTE(1) + 12, &scene->cursorPalette[12], 4, 0x00600100);
    return 0;
}

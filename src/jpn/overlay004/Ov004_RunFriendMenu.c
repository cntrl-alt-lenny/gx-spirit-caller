/* JPN: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "../game/ov004_core.h"

/* A choice of both players has to stand for a moment. If the two do not fit, both choose again. */
int Ov004_RunFriendMenu(void) {
    ConnectScene *scene;

    gOv004_Scene.unk3bd8 = -1;
    scene = &gOv004_Scene;
    if (scene->fade == 0) {
        if (Link_IsConnected() == 0) {
            Ov004_SetNextScreen(SCREEN_MENU);
        }
        switch (scene->step) {
        case STEP_MENU_START:
            Wireless_SetActivity(LINK_NOTHING);
            if (scene->isOpponentReady) {
                Ov004_CloseDialog(&gOv004_Dialog);
                Ov004_ShowStatusText(TEXT_SELECT_ACTION);
                ++scene->step;
            }
            break;
        case STEP_MENU:
            Ov004_ReadFriendMenu();
            if (scene->decided) {
                ++scene->decided;
            }
            if (scene->opponentDecided) {
                ++scene->opponentDecided;
            }
            if (scene->decided > DECISION_FRAMES && scene->opponentDecided > DECISION_FRAMES) {
                if (Ov004_DoFriendChoicesFit()) {
                    scene->isChoicePressed = 1;
                    switch (scene->choice) {
                    case MENU_DUEL:
                        Wireless_SetActivity(LINK_DUEL);
                        break;
                    case MENU_MATCH:
                        Wireless_SetActivity(LINK_MATCH);
                        break;
                    }
                    ++scene->step;
                    scene->answer = ANSWER_YES;
                } else {
                    scene->opponentDecided = 0;
                    scene->decided = 0;
                    Ov004_ShowStatusText(TEXT_OPPONENT_CHOOSES);
                    PLAY_SOUND(SOUND_RETURN);
                }
            }
            break;
        }
    }
    Ov004_DrawFriendMenu();
    return 0;
}

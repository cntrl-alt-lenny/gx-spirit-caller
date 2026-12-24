/* JPN: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "../game/ov004_core.h"

typedef struct {
    u16 command;
    u16 data[(DECK_PACKET_SIZE - 2) / 2];
} DeckPacket;

/* A choice of both players has to stand for a moment. If the two do not fit, both choose again. */
int Ov004_RunMenu(void) {
    ConnectScene *scene;
    u16 noRecipe;
    u16 choice[2];
    DeckPacket deck;
    DeckPacket recipe;

    gOv004_Scene.unk3bd8 = -1;
    scene = &gOv004_Scene;
    if (Link_IsConnected() == 0) {
        scene->nextScreen = SCREEN_LIST;
        scene->step = STEP_RESTART;
        scene->transition = 0;
        scene->slide = 0;
        if (Wh_GetState() != 0) {
            Wireless_Search();
            Wireless_SetActivity(LINK_NOTHING);
        } else {
            func_0201d330();
        }
        switch (IsDialogOpen()) {
        case 0:
            break;
        default:
            Ov004_CloseDialog(&gOv004_Dialog);
            break;
        }
    } else if (Ov004_ReadMenuPacket() == 0 && Wireless_IsBusy() == 0 && scene->fade == 0) {
        if (IsOldGame()) {
            switch (scene->step) {
            case STEP_MENU_START:
                Wireless_SetActivity(LINK_NOTHING);
                if (scene->isOpponentReady != 0) {
                    Ov004_ShowStatusText(TEXT_OLD_GAME);
                    scene->step++;
                    Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_OLD_GAME_HELP),
                                     DIALOG_AT_ONCE);
                    scene->choice = MENU_TRADE;
                }
                break;
            case STEP_MENU:
                if (scene->decided == 0) {
                    scene->decided = 1;
                    choice[0] = PACKET_DECIDED;
                    choice[1] = scene->choice;
                    Link_Send(CHANNEL_MENU, choice, sizeof(choice));
                }
                if (scene->decided != 0) {
                    scene->decided++;
                }
                if (scene->opponentDecided != 0) {
                    scene->opponentDecided++;
                }
                if (scene->decided > DECISION_FRAMES &&
                    scene->opponentDecided > DECISION_FRAMES) {
                    if (Ov004_DoMenuChoicesFit() != 0) {
                        scene->isChoicePressed = 1;
                        if (scene->choice == MENU_TRADE) {
                            Wireless_SetActivity(LINK_TRADE);
                            scene->nextScreen = SCREEN_TRADE;
                            scene->step = STEP_TRADE;
                            scene->cardCount[PLAYER_OPPONENT] = 0;
                            scene->cardCount[PLAYER_SELF] = 0;
                        }
                    } else {
                        scene->opponentDecided = 0;
                        scene->decided = 0;
                    }
                }
                break;
            }
        } else {
            switch (scene->step) {
            case STEP_MENU_START:
                Wireless_SetActivity(LINK_NOTHING);
                if (scene->isOpponentReady != 0) {
                    Ov004_ShowStatusText(TEXT_SELECT_ACTION);
                    scene->step++;
                }
                break;
            case STEP_MENU:
                Ov004_ReadMenu();
                if (scene->decided != 0) {
                    scene->decided++;
                }
                if (scene->opponentDecided != 0) {
                    scene->opponentDecided++;
                }
                if (scene->decided > DECISION_FRAMES &&
                    scene->opponentDecided > DECISION_FRAMES) {
                    if (Ov004_DoMenuChoicesFit() != 0) {
                        scene->isChoicePressed = 1;
                        switch (scene->choice) {
                        case MENU_DUEL:
                            Wireless_SetActivity(LINK_DUEL);
                            scene->step = STEP_DUEL_START;
                            Ov004_ShowStatusText(TEXT_TRANSMITTING);
                            Duel_SetDeck(Link_IsHost() == 0, data_0210596c);
                            break;
                        case MENU_MATCH:
                            Wireless_SetActivity(LINK_MATCH);
                            scene->step = STEP_DUEL_START;
                            Ov004_ShowStatusText(TEXT_TRANSMITTING);
                            Duel_SetDeck(Link_IsHost() == 0, data_0210596c);
                            break;
                        case MENU_TRADE:
                            Wireless_SetActivity(LINK_TRADE);
                            scene->nextScreen = SCREEN_TRADE;
                            scene->step = STEP_TRADE;
                            scene->cardCount[PLAYER_OPPONENT] = 0;
                            scene->cardCount[PLAYER_SELF] = 0;
                            break;
                        case MENU_SEND_RECIPE:
                            Wireless_SetActivity(LINK_SEND_RECIPE);
                            scene->nextScreen = SCREEN_RECIPE;
                            scene->step = STEP_RECIPE;
                            break;
                        case MENU_RECEIVE_RECIPE:
                            Wireless_SetActivity(LINK_RECEIVE_RECIPE);
                            Ov004_ShowStatusText(TEXT_WAITING_FOR_RESPONSE);
                            scene->step = STEP_RECIPE_WAIT;
                            scene->unk80 = 0;
                            Ov004_OpenDialog(&gOv004_Dialog,
                                             GameText_Get(TEXT_WAITING_FOR_RESPONSE),
                                             DIALOG_NO_BUTTON);
                            break;
                        }
                    } else {
                        scene->opponentDecided = 0;
                        scene->decided = 0;
                        Ov004_ShowStatusText(TEXT_OPPONENT_CHOOSES);
                        PLAY_SOUND(SOUND_RETURN);
                    }
                }
                break;
            case STEP_DUEL_START:
            case STEP_NEXT_DUEL_START: {
                int isMatch = (Wireless_GetActivity() == LINK_MATCH);

                scene->opponentChoice = isMatch;
                scene->choice = isMatch;
            }
                scene->isChoicePressed = 1;
                if (scene->isOpponentReady != 0) {
                    if (Wireless_IsParent() != 0) {
                        deck.command = PACKET_DECK;
                        Duel_GetDeck(0, deck.data);
                        Link_Send(CHANNEL_MENU, &deck, DECK_PACKET_SIZE);
                    }
                    Ov004_ShowStatusText(TEXT_TRANSMITTING);
                    scene->step++;
                }
                break;
            case STEP_RECIPE_CHOSEN:
                if (gSharedState.result >= 0) {
                    recipe.command = PACKET_RECIPE;
                    Recipe_Load(0, gSharedState.result, (char *)recipe.data);
                    Link_Send(CHANNEL_MENU, &recipe, DECK_PACKET_SIZE);
                } else {
                    noRecipe = PACKET_NO_RECIPE;
                    Link_Send(CHANNEL_MENU, &noRecipe, sizeof(noRecipe));
                }
                scene->step = STEP_MENU_START;
                scene->opponentChoice = 0;
                scene->choice = 0;
                scene->isOpponentReady = 0;
                scene->opponentDecided = 0;
                scene->decided = 0;
                Ov004_OpenDialog(&gOv004_Dialog, GameText_Get(TEXT_WAITING_FOR_RESPONSE),
                                 DIALOG_NO_BUTTON);
                break;
            case STEP_RECIPE_RECEIVED:
                scene->step = STEP_MENU_START;
                scene->isOpponentReady = 1;
                Ov004_CloseDialog(&gOv004_Dialog);
                break;
            }
        }
    }
    Ov004_UpdateDialog(&gOv004_Dialog);
    if (gOv004_Scene.isOldGame != 0) {
        Ov004_DrawOldGameReturn();
    } else {
        Ov004_DrawMenu();
    }
    Ov004_DrawUpperScreen();
    Ov004_DrawDialog(&gOv004_Dialog);
    func_ov004_021ce10c();
    return 0;
}

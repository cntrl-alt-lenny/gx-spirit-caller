#include "../game/ov004_core.h"

/* Have both chosen the same, or one to send and the other to receive a recipe? */
int Ov004_DoMenuChoicesFit(void) {
    ConnectScene *scene = &gOv004_Scene;
    int choice;

    if (scene->opponentDecided == 0) {
        return 0;
    }
    choice = scene->choice;
    switch (choice) {
    case MENU_DUEL:
    case MENU_MATCH:
    case MENU_TRADE:
        return (choice == scene->opponentChoice) ? 1 : 0;
    case MENU_SEND_RECIPE:
        return (scene->opponentChoice == MENU_RECEIVE_RECIPE) ? 1 : 0;
    case MENU_RECEIVE_RECIPE:
        return (scene->opponentChoice == MENU_SEND_RECIPE) ? 1 : 0;
    }
    return 0;
}

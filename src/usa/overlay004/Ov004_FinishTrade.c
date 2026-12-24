#include "../game/ov004_core.h"

void Ov004_FinishTrade(int isDone) {
    ConnectScene *scene = &gOv004_Scene;
    int player, i;

    if (isDone != 0) {
        int theirCard = scene->cards[PLAYER_OPPONENT][scene->selectedCard[PLAYER_OPPONENT]];

        Card_Take(scene->cards[PLAYER_SELF][scene->selectedCard[PLAYER_SELF]], 1);
        Card_Give(theirCard, 1);
        Ov004_ShowTradeText(TEXT_SAVING);
        Save_Write();
        Ov004_ShowTradeText(0);
        scene->cardCount[PLAYER_SELF]--;
        scene->cardCount[PLAYER_OPPONENT]--;
        for (player = 0; player < PLAYERS; player++) {
            for (i = scene->selectedCard[player]; i < CARD_COUNT(scene, player); i++) {
                int *place = TRADE_CARD(scene, player, i);

                place[0] = place[1];
                Ov004_LoadTradeCard(i + player * TRADE_CARDS, place[0]);
            }
        }
    }
    Ov004_ShowTradeButtons(0);
    scene->hasSelected[PLAYER_SELF] = 0;
    scene->hasSelected[PLAYER_OPPONENT] = 0;
    scene->hasAgreed[PLAYER_SELF] = 0;
    scene->hasAgreed[PLAYER_OPPONENT] = 0;
    scene->selectedCard[PLAYER_SELF] = 0;
    scene->selectedCard[PLAYER_OPPONENT] = 0;
    scene->step--;
    Ov004_DarkenTradeRow(1);
    Ov004_ShowTradeText(TRADE_HELP_TEXT(scene->cursorRow));
}

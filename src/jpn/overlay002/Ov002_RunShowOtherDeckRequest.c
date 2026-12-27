#include "../game/ov002_turn.h"

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_OpenCardList(int player, int mode, int card, int filter);

int Ov002_RunShowOtherDeckRequest(int player) {
    int opponent;

    if (PLAYER_TYPE[player] == COMPUTER_PLAYER) {
        return 1;
    }
    opponent = 1 - player;
    if (DUEL.players[opponent & 1].deckCount == 0) {
        return 1;
    }
    switch (DUEL.requestState) {
    case 0:
        Ov002_ShowPrompt(player, 0xf9);
        DUEL.requestState++;
        return 0;
    case 1:
        Ov002_OpenCardList(opponent, 2, -1, DECK);
        DUEL.requestState++;
        return 0;
    }
    return 1;
}

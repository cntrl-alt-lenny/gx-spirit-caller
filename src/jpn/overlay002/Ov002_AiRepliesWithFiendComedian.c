#include "../game/ov002_ai.h"

extern char data_ov002_022cf0a0[];
extern char data_ov002_022cf09c[];

int Ov002_AiRepliesWithFiendComedian(Ov002Effect *effect) {
    int player = effect->player;
    int opponent = (1 - player) & 1;
    int owner = player & 1;
    int opponentGrave = *(int *)(data_ov002_022cf0a0 + opponent * (int)sizeof(Ov002Player));
    int ownDeck = *(int *)(data_ov002_022cf09c + owner * (int)sizeof(Ov002Player));

    if ((unsigned)opponentGrave >= (unsigned)ownDeck) {
        return 0;
    }
    return opponentGrave >= 3 ? 1 : 0;
}

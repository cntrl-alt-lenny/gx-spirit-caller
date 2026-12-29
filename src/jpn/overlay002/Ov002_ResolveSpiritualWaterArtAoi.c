#include "../game/ov002_effect.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_request.h"

typedef unsigned short u16;
typedef unsigned int u32;

int Ov002_ResolveSpiritualWaterArtAoi(Ov002Effect *arg)
{
    int inv;

    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if ((int)gOv002_Duel.players[(1 - arg->player) & 1].handCount == 0) {
            return 0;
        }
        Ov002_RequestChooseOtherHandCard(arg->player, arg->id, 1);
        return 0x7f;
    case 0x7f:
        inv = 1 - arg->player;
        Ov002_SendHandCardToGrave(inv,
                &gOv002_Duel.players[inv & 1].hand[gOv002_DuelRequestAndReply.reply[0]], 1);
        return 0;
    }
    return 0;
}

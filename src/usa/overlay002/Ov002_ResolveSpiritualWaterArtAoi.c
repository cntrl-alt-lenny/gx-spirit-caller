#include "../game/ov002_duel.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_request.h"

typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 a;
    u16 b : 1;
} Arg;

extern struct { char pad[0xb0]; u16 idx; } gOv002_DuelRequestAndReply;

int Ov002_ResolveSpiritualWaterArtAoi(Arg *arg)
{
    int inv;

    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if ((int)gOv002_Duel.players[(1 - arg->b) & 1].handCount == 0) {
            return 0;
        }
        Ov002_RequestChooseOtherHandCard(arg->b, arg->a, 1);
        return 0x7f;
    case 0x7f:
        inv = 1 - arg->b;
        Ov002_SendHandCardToGrave(inv,
                &gOv002_Duel.players[inv & 1].hand[gOv002_DuelRequestAndReply.idx], 1);
        return 0;
    }
    return 0;
}

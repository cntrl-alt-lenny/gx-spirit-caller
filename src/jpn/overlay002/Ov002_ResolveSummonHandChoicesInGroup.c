#include "../game/ov002_effect.h"
#include "../game/ov002_duel.h"

struct State { char pad[0x5a8]; int state; int count; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];

extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);
extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void Ov002_RequestCardPrompt(int player, int effectId);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp, int sourceAndFlags);
int Ov002_ResolveSummonHandChoicesInGroup(Ov002Effect *self, Ov002Effect *unused1) {
    int side = gOv002_Duel.turnPlayer ^ gOv002_Chain.count;
    switch (gOv002_Chain.state) {
    case 128:
        Ov002_BeginEventGroup();
        gOv002_Chain.count = 0;
        return 127;
    case 127: {
        int saved = self->player;
        int result;
        self->player = (u16)side;
        result = Ov002_CanActivateSummonFromHandList(self, unused1);
        self->player = (u16)saved;
        if (result == 0) return 100;
        if (gOv002_PlayerTypes[side] == 1)
            gOv002_Duel.replyValues[0] = 1;
        else
            Ov002_RequestCardPrompt(side, self->id);
        return 126;
    }
    case 126:
        if (gOv002_Duel.replyValues[0] == 0) return 100;
        Ov002_RequestChooseHandCard(side, self->id);
        return 125;
    case 125:
        Ov002_StartSpecialSummonAskPosition(side, &gOv002_Duel.players[side & 1].hand[gOv002_Duel.replyValues[0]], 1, self->id << 16);
        return 100;
    case 100: {
        int count = ++gOv002_Chain.count;
        if (count < 2) return 127;
        Ov002_EndEventGroup();
        return 0;
    }
    default: return 0;
    }
}

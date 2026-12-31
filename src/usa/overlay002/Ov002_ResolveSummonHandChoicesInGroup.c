#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_events.h"
#include "../game/ov002_request.h"
#include "../game/ov002_summon.h"

int Ov002_ResolveSummonHandChoicesInGroup(Ov002Effect *self, Ov002Effect *unused1) {
    int side = gOv002_Duel.turnPlayer ^ gOv002_Chain.resolveValue;
    switch (gOv002_Chain.resolveResult) {
    case 128:
        Ov002_BeginEventGroup();
        gOv002_Chain.resolveValue = 0;
        return 127;
    case 127: {
        int saved = self->player;
        int result;
        self->player = (u16)side;
        result = Ov002_CanActivateSummonFromHandList(self, unused1);
        self->player = (u16)saved;
        if (result == 0) {
            return 100;
        }
        if (gOv002_PlayerTypes[side] == 1) {
            gOv002_Duel.replyValues[0] = 1;
        } else {
            Ov002_RequestCardPrompt(side, self->id);
        }
        return 126;
    }
    case 126:
        if (gOv002_Duel.replyValues[0] == 0) {
            return 100;
        }
        Ov002_RequestChooseHandCard(side, self->id);
        return 125;
    case 125:
        Ov002_StartSpecialSummonAskPosition(side, &gOv002_Duel.players[side & 1].hand[gOv002_Duel.replyValues[0]], 1, self->id << 16);
        return 100;
    case 100: {
        int count = ++gOv002_Chain.resolveValue;
        if (count < 2) {
            return 127;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    default: return 0;
    }
}

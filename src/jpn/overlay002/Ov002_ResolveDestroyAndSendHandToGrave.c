#include "../game/ov002_chain.h"
#include "../game/ov002_events.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveDestroyAndSendHandToGrave(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov002_BeginEventGroup();
        Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect));
        return 0x7f;
    case 0x7f: {
        int player = 1 - effect->player;
        if (gOv002_Duel.players[player & 1].handCount != 0) {
            Ov002_SendHandCardToGrave(player, gOv002_Duel.players[player & 1].hand, 0);
            return 0x7f;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    }
    return 0;
}

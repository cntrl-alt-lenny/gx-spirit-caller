#include "../game/ov002_chain.h"

extern void Ov002_BeginEventGroup(void);
extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_DestroySlots(Ov002Effect *effect, int mask);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void Ov002_EndEventGroup(void);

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

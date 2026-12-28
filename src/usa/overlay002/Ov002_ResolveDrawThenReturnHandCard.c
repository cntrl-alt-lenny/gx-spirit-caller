#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveDrawCards(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern void Ov002_RequestChooseHandCard(int player, int effectId);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int onTop);

int Ov002_ResolveDrawThenReturnHandCard(Ov002Effect *effect, Ov002Effect *previous) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        EFFECTS.targetIndex = DUEL.players[effect->player & 1].handCount;
        Ov002_ResolveDrawCards(effect, previous);
        return 0x7f;
    case 0x7f: {
        u32 value = DUEL.players[effect->player & 1].handCount;
        if (value == 0) {
            return 0;
        }
        if (value <= EFFECTS.targetIndex) {
            return 0;
        }
        Ov002_RequestChooseHandCard(effect->player, effect->id);
        return 0x7e;
    }
    case 0x7e:
        if (DUEL.replyValues[1] != 0) {
            Ov002_QueueMoveCopyHandToDeck(effect->player, DUEL.replyValues[0], 0);
        }
        return 0;
    default:
        return 0;
    }
}

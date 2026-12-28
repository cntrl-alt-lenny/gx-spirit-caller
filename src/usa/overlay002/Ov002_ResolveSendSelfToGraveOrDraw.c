#include "../game/ov002_chain.h"

extern int Ov002_ResolveSendActiveSelfToGrave(Ov002Effect *effect, Ov002Effect *unusedPrevious);
extern int Ov002_ResolveDrawCards(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveSendSelfToGraveOrDraw(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == 5) {
        return Ov002_ResolveSendActiveSelfToGrave(effect, previous);
    }
    return Ov002_ResolveDrawCards(effect, previous);
}

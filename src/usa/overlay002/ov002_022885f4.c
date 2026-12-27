#include "../game/ov002_ai.h"

int Ov002_AiHasLinkToReplyTo(Ov002Effect *effect, Ov002Effect *previous) {
    (void)effect;
    return (previous != 0);
}

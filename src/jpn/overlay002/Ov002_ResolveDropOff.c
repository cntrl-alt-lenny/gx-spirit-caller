#include "../game/ov002_effect_steps.h"

/* The low bits of the event value are the copy of the drawn card. */
typedef struct {
    u32 copy : 9;
} DrawnCopy;

extern int Ov002_FindInHand(int player, u32 copy);
extern void Ov002_DiscardHandCard(int player, int handIndex, int opposing);

/* Discards the drawn card from the other player's hand. */
int Ov002_ResolveDropOff(Ov002Effect *effect) {
    int handIndex = Ov002_FindInHand(1 - effect->player, ((DrawnCopy *)&effect->value)->copy);

    if (handIndex >= 0) {
        Ov002_DiscardHandCard(1 - effect->player, handIndex, 1);
    }
    return 0;
}

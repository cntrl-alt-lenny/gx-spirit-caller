/* Ov002_StartPitchBlackPowerStone: run Ov002_StartOfferEffectAndApplyCost; when it is finished, call func_ov002_021d90f0 with
 * 3 for the card's own slot, unless the card is in another state. */
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 slot : 5;
    u16 kind : 6;
    u16 state : 2;
    u16 rest : 2;
} Card;

struct Ov002Effect;
extern int Ov002_StartOfferEffectAndApplyCost(Card *effect, struct Ov002Effect *previous);
extern void func_ov002_021d90f0(int player, int slot, int amount);

int Ov002_StartPitchBlackPowerStone(Card *self, struct Ov002Effect *arg1) {
    if (Ov002_StartOfferEffectAndApplyCost(self, arg1) != 0) {
        if (self->state == 0) func_ov002_021d90f0(self->player, self->slot, 3);
        return 1;
    }
    return 0;
}

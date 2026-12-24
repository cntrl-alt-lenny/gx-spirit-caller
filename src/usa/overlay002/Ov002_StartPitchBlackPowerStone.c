/* Ov002_StartPitchBlackPowerStone: run func_ov002_021f600c; when it is finished, call func_ov002_021d90f0 with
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

extern int func_ov002_021f600c(Card *self, int);
extern void func_ov002_021d90f0(int player, int slot, int amount);

int Ov002_StartPitchBlackPowerStone(Card *self, int arg1) {
    if (func_ov002_021f600c(self, arg1) != 0) {
        if (self->state == 0) func_ov002_021d90f0(self->player, self->slot, 3);
        return 1;
    }
    return 0;
}

/* func_ov002_021f8244: run func_ov002_021f60fc; when it is finished, call func_ov002_021d91e0 with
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

extern int func_ov002_021f60fc(Card *self);
extern void func_ov002_021d91e0(int player, int slot, int amount);

int func_ov002_021f8244(Card *self) {
    if (func_ov002_021f60fc(self) != 0) {
        if (self->state == 0) func_ov002_021d91e0(self->player, self->slot, 3);
        return 1;
    }
    return 0;
}

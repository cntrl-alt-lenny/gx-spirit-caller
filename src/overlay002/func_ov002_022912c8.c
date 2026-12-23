/* func_ov002_022912c8: func_ov002_0227da98 for the card's own player. */
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 rest : 15;
} Card;

extern int func_ov002_0227da98(int player);

int func_ov002_022912c8(Card *self) {
    return func_ov002_0227da98(self->player);
}

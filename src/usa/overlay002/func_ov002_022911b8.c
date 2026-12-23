/* func_ov002_022911b8: func_ov002_0227d9a8 for the card's own player. */
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 rest : 15;
} Card;

extern int func_ov002_0227d9a8(int player);

int func_ov002_022911b8(Card *self) {
    return func_ov002_0227d9a8(self->player);
}

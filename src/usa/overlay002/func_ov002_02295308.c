/* func_ov002_02295308: func_ov002_02281884 for the card's own player and card 0x15a3. */
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 rest : 15;
} Card;

extern int func_ov002_02281884(int player, int id);

int func_ov002_02295308(Card *self) {
    return func_ov002_02281884(self->player, 0x15a3);
}

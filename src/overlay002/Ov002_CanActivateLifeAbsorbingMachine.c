/* Ov002_CanActivateLifeAbsorbingMachine: func_ov002_021b4098 for the card's own player, kind 11 and card 0x14c0. */
typedef unsigned short u16;

typedef struct {
    u16 id;
    u16 player : 1;
    u16 rest : 15;
} Card;

extern int func_ov002_021b4098(int player, int kind, int id);

int Ov002_CanActivateLifeAbsorbingMachine(Card *self) {
    return func_ov002_021b4098(self->player, 11, 0x14c0);
}

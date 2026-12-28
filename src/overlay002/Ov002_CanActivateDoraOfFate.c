#include "game/ov002_effect.h"

/* Ov002_CanActivateDoraOfFate: frameless-leaf C-39 bit-compare -> g.fcec != bit0. */
typedef unsigned short u16;
extern char data_ov002_022d016c[];
int Ov002_CanActivateDoraOfFate(Ov002Effect *s) {
    return *(int *)(data_ov002_022d016c + 0xcec) != s->player;
}

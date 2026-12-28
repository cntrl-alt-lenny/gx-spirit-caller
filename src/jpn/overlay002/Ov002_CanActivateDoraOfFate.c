#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern char data_ov002_022d008c[];
int Ov002_CanActivateDoraOfFate(Ov002Effect *s) {
    return *(int *)(data_ov002_022d008c + 0xcec) != s->player;
}

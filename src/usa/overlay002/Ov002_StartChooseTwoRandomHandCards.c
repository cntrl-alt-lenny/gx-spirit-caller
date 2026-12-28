#include "../game/ov002_effect.h"

extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);
extern void Ov002_RequestRandomHandChoice(int player, int removeCount);

int Ov002_StartChooseTwoRandomHandCards(Ov002Effect *p) {
    if (Ov002_CountHandExceptSource(p, p->player) >= 2) {
        Ov002_RequestRandomHandChoice(p->player, 2);
        p->targets[2] = 1;
    }
    return 1;
}

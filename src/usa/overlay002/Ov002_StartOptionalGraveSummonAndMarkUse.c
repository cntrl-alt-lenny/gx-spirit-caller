#include "../game/ov002_duel.h"

struct S640 {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short pad : 15;
    unsigned short f4;
    unsigned short f6;
    unsigned short f8;
    unsigned short fa;
    unsigned short fc;
    unsigned short fe;
    unsigned short f10;
    unsigned short f12;
    unsigned int id : 9;
    unsigned int rest : 23;
};

struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);
extern unsigned int Ov002_FindCard(unsigned int copy);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Ov002_StartOptionalActivation(struct S640 *effect, struct Ov002Effect *previous);
extern int Ov002_StartMarkOncePerTurn(struct S640 *effect, struct Ov002Effect *arg1);

int Ov002_StartOptionalGraveSummonAndMarkUse(struct S640 *self, struct Ov002Effect *arg1) {
    unsigned int v;
    unsigned char lo;
    unsigned short hi;
    unsigned short a;
    int r;

    if (Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, arg1) == 0) return -1;
    v = Ov002_FindCard(self->id);
    a = v;
    lo = v;
    hi = v >> 16;
    if (((a >> 8) & 0xff) == 0xe) {
        if (Card_IsMonster(gOv002_Duel.records[self->id].id) != 0) {
            if (Ov002_CanSpecialSummonFromGrave(self->b0, lo, hi) != 0) {
                r = Ov002_StartOptionalActivation(self, arg1);
                if (r == 1) Ov002_StartMarkOncePerTurn(self, arg1);
                return r;
            }
        }
    }
    return -1;
}

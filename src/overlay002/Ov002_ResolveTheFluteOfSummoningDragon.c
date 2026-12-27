/* Ov002_ResolveTheFluteOfSummoningDragon: type-tag guard (bits 6:11 of self+2). Unless
 * type==0x23, first gate on Ov002_CountFaceUpCards(0x128b) != 0; either way,
 * fall through to forward (self, arg1) to Ov002_ResolveSpecialSummonFromHand. */

typedef struct {
    unsigned short f0;
    unsigned short h2;
} Obj;

extern int Ov002_CountFaceUpCards(int arg0);
extern int Ov002_ResolveSpecialSummonFromHand(void *effect, int previous);

int Ov002_ResolveTheFluteOfSummoningDragon(Obj *self, int arg1) {
    unsigned int type = ((unsigned int)(self->h2 << 20)) >> 26;
    if (type != 0x23) {
        if (Ov002_CountFaceUpCards(0x128b) == 0) return 0;
    }
    return Ov002_ResolveSpecialSummonFromHand(self, arg1);
}

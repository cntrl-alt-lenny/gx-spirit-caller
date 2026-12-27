/* Tag 0x23 skips the face-up card check before Ov002_CanActivateSummonFromHandList. */

struct F02200400_F2 {
    unsigned short        : 6;
    unsigned short field6 : 6;
    unsigned short        : 4;
};
struct F02200400_Self {
    unsigned short f0;
    struct F02200400_F2 f2;
};

extern int Ov002_CountFaceUpCards(int code);
extern int Ov002_CanActivateSummonFromHandList(struct F02200400_Self *effect, int context);

int Ov002_CanActivateTheFluteOfSummoningDragon(struct F02200400_Self *self, int arg1) {
    if (self->f2.field6 != 0x23) {
        if (Ov002_CountFaceUpCards(0x128b) == 0) return 0;
    }
    return Ov002_CanActivateSummonFromHandList(self, arg1);
}

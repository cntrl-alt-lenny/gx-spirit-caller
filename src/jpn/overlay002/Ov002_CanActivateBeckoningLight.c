struct Self0 { unsigned short f0; unsigned short bit0 : 1; unsigned short _r : 15; };

extern int Ov002_CountHandExceptSource(struct Self0 *self, int bit0);
extern int Ov002_CountInGraveByAttribute(int player, int attribute);

int Ov002_CanActivateBeckoningLight(struct Self0 *self) {
    int result1 = Ov002_CountHandExceptSource(self, self->bit0);
    int result2 = Ov002_CountInGraveByAttribute(self->bit0, 1);
    if (result2 == 0) return 0;
    if (result1 != 0) {
        return result1 <= result2;
    }
    return 0;
}

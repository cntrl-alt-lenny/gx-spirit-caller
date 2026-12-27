typedef struct {
    unsigned short w0;
    unsigned short bit0 : 1;
    unsigned short pad1 : 13;
    unsigned short bit14 : 1;
    unsigned short pad15 : 1;
} S021ff3bc;
struct Self {
    S021ff3bc hdr;
    char pad[0x10];
    int id;
};
struct Entry { unsigned int card : 13; unsigned int rest : 19; };
extern int Ov002_CanActivateSpecialSummonWithFreeZone(void *effect, int);
extern int Ov002_FindCard(int copy);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Card_IsMonster(int id);
extern int func_ov002_021c33e4(int player, int gravePlayer, int graveIndex);
int Ov002_CanActivateSummonStoredGraveCopy(struct Self *self, int arg1) {
    int result;
    unsigned short lo;
    int byte1;
    int hi;
    int byte0;
    struct Entry *p;
    if (Ov002_CanActivateSpecialSummonWithFreeZone(&self->hdr, arg1) == 0) return 0;
    result = Ov002_FindCard(self->id);
    lo = (unsigned short)result;
    hi = (unsigned short)((unsigned int)result >> 16);
    byte1 = (lo >> 8) & 0xff;
    byte0 = result & 0xff;
    p = Ov002_GetCardWord(byte0, byte1, hi);
    if (byte1 != 14) return 0;
    if (Card_IsMonster(p->card) != 0) {
        if (func_ov002_021c33e4(self->hdr.bit0, byte0, hi) != 0) return 1;
    }
    return 0;
}











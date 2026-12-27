/* Ov002_CanActivateMakiu: Guard (b6_11==0x23 || global==2), then
 * return Ov002_CountMonstersWithFilters(1-bit0, 1, 0) > 0. */
typedef unsigned short u16;

struct S022038d8 {
    u16 f0;
    u16 bit0 : 1;
    u16 b1_5 : 5;
    u16 b6_11 : 6;
    u16 b12_15 : 4;
};

extern char data_ov002_022d016c[];
extern int Ov002_CountMonstersWithFilters(unsigned int side, unsigned int k1, unsigned int k2);

int Ov002_CanActivateMakiu(struct S022038d8 *self) {
    if (self->b6_11 != 0x23 && *(int *)(data_ov002_022d016c + 0xcf8) != 2)
        return 0;
    return Ov002_CountMonstersWithFilters(1 - self->bit0, 1, 0) > 0;
}

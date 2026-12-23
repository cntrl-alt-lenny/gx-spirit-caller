/* func_ov002_0220c320 (ov002): only for type6 == 0xf with the +0x14 word's
 * bit 21 equal to the card's side bit: both checks must pass, then report
 * whether that side's 022cf17c count is non-zero. */
typedef unsigned short u16;

struct Self0220c320 {
    u16 id;
    u16 b0 : 1;
    u16 sub5 : 5;
    u16 type6 : 6;
    u16 pad : 4;
    u16 f4[8];
    unsigned int pad14 : 21;
    unsigned int side14 : 1;
    unsigned int rest14 : 10;
};

struct Player022cf17c {
    int count;
    unsigned char rest[0x864];
};

extern struct Player022cf17c data_ov002_022cf17c[];
extern int func_ov002_021ff354(struct Self0220c320 *self, int arg1);
extern int func_ov002_021ff3bc(struct Self0220c320 *self, int arg1);

int func_ov002_0220c320(struct Self0220c320 *self, int arg1) {
    if (self->type6 == 0xf) {
        if (self->side14 != self->b0)
            return 0;
        if (func_ov002_021ff3bc(self, arg1) == 0)
            return 0;
        if (func_ov002_021ff354(self, arg1) == 0)
            return 0;
        return data_ov002_022cf17c[self->b0 & 1].count != 0;
    }
    return 0;
}

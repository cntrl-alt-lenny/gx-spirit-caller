/* Sibling of the 021d5xxx arg-pack cluster. */

extern void func_ov002_021d59c4(int i, int j, int packed, int one);

void func_ov002_021d5ec4(int arg0, int arg1) {
    unsigned char lo;
    unsigned char hi;
    unsigned short packed16;
    int i;
    int j;

    lo = (unsigned char)arg0;
    hi = (unsigned char)arg1;
    packed16 = (unsigned short)(lo | (hi << 8));
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            func_ov002_021d59c4(i, j, packed16, 1);
        }
    }
}

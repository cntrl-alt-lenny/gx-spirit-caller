/* func_ov002_0226dea0: gate on bit17 of the per-(arg0&1)-row
 * data_ov002_022cf1a8 entry being clear, then on Ov002_SlotHasEffect and
 * Ov002_CountActiveCards guards. Then count how many of 5 iterations (i=0..4)
 * of Ov002_CanTribute(1-arg0,1-arg0,i) are nonzero; return count>=2. */
extern int data_ov002_022cf1a8[];
extern int Ov002_SlotHasEffect(int arg0, int a, int b);
extern int Ov002_CountActiveCards(int a);
extern int Ov002_CanTribute(int a, int b, int c);

int func_ov002_0226dea0(int arg0) {
    int rowOff = (arg0 & 1) * 0x868;
    int count = 0;
    int entry = *(int *)((char *)data_ov002_022cf1a8 + rowOff);
    int i, other;

    if (((unsigned int)entry >> 17) & 1)
        return count;
    if (Ov002_SlotHasEffect(arg0, 11, 0x12f3) != 0)
        return count;
    if (Ov002_CountActiveCards(0x13f2) > 0)
        return count;

    i = count;
    other = 1 - arg0;
    do {
        if (Ov002_CanTribute(other, other, i) != 0)
            count++;
        i++;
    } while (i <= 4);

    return count >= 2;
}

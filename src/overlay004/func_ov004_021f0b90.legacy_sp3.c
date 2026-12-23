extern int func_0208bde0(int numer, int denom);
extern unsigned short data_ov004_02293bd0;

int func_ov004_021f0b90(int value)
{
    int base = func_0208bde0(data_ov004_02293bd0, 0x1d);
    int i;

    for (i = 0; i < 4; i++, base++) {
        if (base == value) {
            return i;
        }
    }
    return -1;
}

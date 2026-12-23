extern void MATHi_CRC32UpdateRev(int a, int *out, int b, int c);

int MATH_CalcCRC32(int a, int b, int c) {
    int out = -1;
    MATHi_CRC32UpdateRev(a, &out, b, c);
    return ~out;
}

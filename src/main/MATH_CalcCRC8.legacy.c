extern void MATHi_CRC8Update(int a, unsigned char *out, int b, int c);

int MATH_CalcCRC8(int a, int b, int c) {
    unsigned char out = 0;
    MATHi_CRC8Update(a, &out, b, c);
    return out;
}

extern void MATHi_CRC32UpdateRev(int table, int *crcPtr, int data, int len);

int MATH_CalcCRC32(int table, int data, int size) {
    int out = -1;
    MATHi_CRC32UpdateRev(table, &out, data, size);
    return ~out;
}

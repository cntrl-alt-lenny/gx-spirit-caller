extern void MATHi_CRC32UpdateRev(unsigned int *table, unsigned int *crcPtr, const void *data,
    unsigned int len);

int MATH_CalcCRC32(unsigned int *table, const void *data, int size) {
    unsigned int out = -1;
    MATHi_CRC32UpdateRev(table, &out, data, size);
    return ~out;
}

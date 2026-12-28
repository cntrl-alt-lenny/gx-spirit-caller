extern void MATHi_CRC8Update(unsigned char *table, unsigned char *state_ptr,
    const unsigned char *data, unsigned int len);

int MATH_CalcCRC8(unsigned char *table, const void *data, int size) {
    unsigned char out = 0;
    MATHi_CRC8Update(table, &out, data, size);
    return out;
}

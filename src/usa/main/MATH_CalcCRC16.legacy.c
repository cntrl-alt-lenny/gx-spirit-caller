extern void MATHi_CRC16UpdateRev(unsigned short *table, unsigned short *state_ptr,
    unsigned char *data, unsigned int len);

int MATH_CalcCRC16(void *table, void *data, int length) {
    unsigned short out = 0;

    MATHi_CRC16UpdateRev(table, &out, data, length);
    return out;
}

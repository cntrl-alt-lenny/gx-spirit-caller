extern void MATHi_CRC8Update(int table, unsigned char *state_ptr, int data, int len);

int MATH_CalcCRC8(int table, int data, int size) {
    unsigned char out = 0;
    MATHi_CRC8Update(table, &out, data, size);
    return out;
}

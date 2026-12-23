unsigned int func_02064430(unsigned char *data, int offset) {
    unsigned short high = (data[offset] << 8) & 0xff00;
    return high | data[offset + 1];
}

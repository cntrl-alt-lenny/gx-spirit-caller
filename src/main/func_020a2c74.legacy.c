unsigned short func_020a2c74(unsigned short *data, int size) {
    unsigned int sum = 0;
    int count;

    for (count = size >> 1; count > 0; count--) {
        sum += *data++;
    }
    sum = (sum & 0xffff) + (sum >> 16);
    sum += sum >> 16;
    return sum ^ 0xffff;
}

extern void func_020a6810(unsigned short *table, unsigned short *state_ptr, unsigned char *data, unsigned int len);

int func_020a6720(void *table, void *data, int length) {
    unsigned short out = 0;
    func_020a6810(table, &out, data, length);
    return out;
}

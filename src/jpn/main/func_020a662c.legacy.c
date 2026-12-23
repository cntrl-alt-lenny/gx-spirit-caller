extern void func_020a671c(unsigned short *table, unsigned short *state_ptr, unsigned char *data, unsigned int len);

int func_020a662c(void *table, void *data, int length) {
    unsigned short out = 0;
    func_020a671c(table, &out, data, length);
    return out;
}

extern void func_020a66d8(void *buf, unsigned int poly);
extern int func_020a65f4(int a, int b, int c);

int func_020530a0(char *p) {
    unsigned int table[256];
    int crc;

    func_020a66d8(table, 0xedb88320);
    crc = func_020a65f4((int)table, (int)p, 0x3c);
    return crc == *(int *)(p + 0x3c);
}

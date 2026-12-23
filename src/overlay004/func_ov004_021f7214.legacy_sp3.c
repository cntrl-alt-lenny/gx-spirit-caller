extern char *data_ov004_02293c1c;
extern void func_020944a4(const void *src, void *dst, unsigned int size);

void func_ov004_021f7214(char *src, int x, int len, int rows)
{
    char *dst = data_ov004_02293c1c + 4 + x * 2;
    int i;

    for (i = 0; i < rows; i++) {
        func_020944a4(src, dst, len * 2);
        src += 0x40;
        dst += 0x40;
    }
}

extern signed char data_02104bce[];
extern char data_02104bd0[];
extern unsigned char data_02104c18[];
extern char *func_020aad04(char *dst, const char *src);
extern void func_02094688(const void *src, void *dst, unsigned int size);

void func_02012470(int index, unsigned char *dst) {
    dst[0] = data_02104bce[index];
    func_020aad04((char *)dst + 1, data_02104bd0 + index * 0x1a);
    func_02094688(data_02104c18 + index * 0x108, dst + 0x1c, 0x108);
}

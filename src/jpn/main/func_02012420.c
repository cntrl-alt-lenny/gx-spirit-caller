extern unsigned char data_02104bce[];
extern char data_02104bd0[];
extern unsigned char data_02104c18[];
extern char *func_020aad04(char *dst, const char *src);
extern void func_02094688(const void *src, void *dst, unsigned int size);

void func_02012420(int index, unsigned char *src) {
    data_02104bce[index] = src[0];
    func_020aad04(data_02104bd0 + index * 0x1a, (char *)src + 1);
    func_02094688(src + 0x1c, data_02104c18 + index * 0x108, 0x108);
}

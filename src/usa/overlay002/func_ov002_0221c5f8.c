extern void func_ov002_021ae320(unsigned int a0, int a1);
extern void func_ov002_021af8f0(unsigned int a0, int a1, unsigned short a2, int a3);
extern int func_ov002_021afa94(void);
extern void func_ov002_021d7c1c(void *a0, unsigned int a1, int a2);
extern void func_ov002_021e267c(unsigned int a0, unsigned short a1, int a2, int a3);
extern int func_ov002_022535a4(unsigned int a0, unsigned short a1, int a2);
extern char data_ov002_022ce1a8[];
extern char data_ov002_022d008c[];

int func_ov002_0221c5f8(void *arg0) {
    if (*(int *)(data_ov002_022d008c + 0xCF8) != 5) {
        if (((unsigned int)(*(unsigned short *)((char *)arg0 + 4) << 0x1D) >> 0x1F) != 0) {
            return 0;
        }
        func_ov002_021e267c((unsigned int)(*(unsigned short *)((char *)arg0 + 2) << 0x1F) >> 0x1F, *(unsigned short *)((char *)arg0 + 0), 1, 0);
        return 0;
    }
    switch (*(int *)(data_ov002_022ce1a8 + 0x5A8)) {
    case 0x80:
        if (func_ov002_022535a4((unsigned int)(*(unsigned short *)((char *)arg0 + 2) << 0x1F) >> 0x1F, *(unsigned short *)((char *)arg0 + 0), 0) == 0) {
            return 0;
        }
        func_ov002_021ae320((unsigned int)(*(unsigned short *)((char *)arg0 + 2) << 0x1F) >> 0x1F, 0x4D);
        return 0x7F;
    case 0x7F:
        func_ov002_021af8f0((unsigned int)(*(unsigned short *)((char *)arg0 + 2) << 0x1F) >> 0x1F, 6, *(unsigned short *)((char *)arg0 + 0), 0);
        return 0x7E;
    case 0x7E:
        func_ov002_021d7c1c(arg0, (unsigned int)(*(unsigned short *)((char *)arg0 + 2) << 0x1F) >> 0x1F, func_ov002_021afa94());
        return 0x78;
    default:
        return 0;
    }
}

typedef struct {
    char pad[0x60];
    unsigned int f60;
} Hdr;

extern Hdr *data_021025f8;
extern void func_0209d05c(unsigned int cmd, int a);

unsigned int func_0209cc48(void) {
    func_0209d05c(0xb8000000, 0);
    *(volatile unsigned int *)0x040001a4 = ((data_021025f8->f60 & ~0x07000000) | 0xa7000000) & ~0x1fff;
    while (!(*(volatile unsigned int *)0x040001a4 & 0x800000)) {
    }
    return *(volatile unsigned int *)0x04100010;
}

/* func_ov012_021cbeb4: bring the overlay's graphics up. Resets the core
 * (func_020058b4 / func_ov000_021aae70 / func_ov012_021ca340), hands two banks
 * (data_ov012_021cc6a0[0x190] / [0x524]) to the VRAM mapper, then installs the
 * four cell transfers (func_0201ef3c) for the e8/ec/f0/bc surfaces and powers
 * the two engines (func_02005c60 1 & 2). (ov012_core.h) */
extern void func_020058b4(void);
extern void func_ov000_021aae70(void);
extern void func_ov012_021ca340(void);
extern void func_ov000_021b3810(int);
extern void func_ov000_021aaec4(void *);
extern void func_0201ef3c(int, void *, void *);
extern void func_0202c1ac(void);
extern void func_02005c60(int);
extern char data_ov012_021cc6a0[];
extern struct {
    char pad0[0x88];
    int unk88[7];
    char sizeA4[8];
    char padac[0x18];
    int sprites0[10];
    int sprites1[3];
    int sprites2[8];
    char size0[8];
    char size1[8];
    char size2[8];
    char pad130[0x60];
    char scroll[200];
} data_ov012_021cc6dc;

void func_ov012_021cbeb4(void) {
    func_020058b4();
    func_ov000_021aae70();
    func_ov012_021ca340();
    func_ov000_021b3810(*(int *)(data_ov012_021cc6a0 + 0x190));
    func_ov000_021b3810(*(int *)(data_ov012_021cc6a0 + 0x524));
    func_ov000_021aaec4(data_ov012_021cc6dc.scroll);
    func_0201ef3c(*(int *)(data_ov012_021cc6a0 + 0xe8), data_ov012_021cc6dc.sprites0, data_ov012_021cc6dc.size0);
    func_0201ef3c(*(int *)(data_ov012_021cc6a0 + 0xec), data_ov012_021cc6dc.sprites1, data_ov012_021cc6dc.size1);
    func_0201ef3c(*(int *)(data_ov012_021cc6a0 + 0xf0), data_ov012_021cc6dc.sprites2, data_ov012_021cc6dc.size2);
    func_0201ef3c(*(int *)(data_ov012_021cc6a0 + 0xbc), data_ov012_021cc6dc.unk88, data_ov012_021cc6dc.sizeA4);
    func_0202c1ac();
    func_02005c60(1);
    func_02005c60(2);
}

/* func_ov006_021b7bb0: sort one of the five lists (4 bytes per entry) with
 * func_020a97b8 (qsort). switch(b) selects the list (b>4 leaves it unset, as
 * the original does), the 16-bit value at tile+0x62 is its length, and a flag
 * chooses the comparison function.
 */
extern void func_ov006_021b81dc(void *self, int b);
extern void func_ov006_021b831c(void *self, int b, int c);
extern void func_ov006_021b8fa8(void *self, int b, void *tile);
typedef int (*Compare)(const void *, const void *);
extern void func_020a97b8(void *base, unsigned int count, unsigned int size, Compare compare);
extern int func_ov006_021b940c(unsigned short *a, unsigned short *b);
extern int func_ov006_021b9010(unsigned short *a, unsigned short *b);
extern void func_ov006_021b8544(void *self, int b);

int func_ov006_021b7bb0(char *self, int b) {
    char *tile;
    int val;
    char *p;

    func_ov006_021b81dc(self, b);
    func_ov006_021b831c(self, b, 1);

    switch (b) {
    case 0: p = self + 0x198 + 0x9800; break;
    case 1: p = self + 0x358 + 0xb000; break;
    case 2: p = self + 0x158 + 0xb800; break;
    case 3: p = self + 0x358 + 0xbc00; break;
    case 4: p = self + 0x58 + 0xc400; break;
    }

    tile = self + (b << 1) + 0xc600;
    val = *(unsigned short *)(tile + 0x62);
    func_ov006_021b8fa8(self, b, tile);

    if (*(int *)(self + 0x6000 + 0x29c) != 0) {
        func_020a97b8(p, val, 4, (Compare)func_ov006_021b940c);
    } else {
        func_020a97b8(p, val, 4, (Compare)func_ov006_021b9010);
    }

    func_ov006_021b8544(self, b);
    return 1;
}

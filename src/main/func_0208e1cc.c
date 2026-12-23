/* func_0208e1cc: BG screen base address from DISPCNT and BGxCNT. */

#define DISPCNT (*(volatile unsigned long *)0x04000000)
#define BG0CNT (*(volatile unsigned short *)0x0400000a)

void *func_0208e1cc(void) {
    int sz = (BG0CNT & 0x1f00) >> 8;
    int base = (DISPCNT & 0x38000000) >> 27;
    return (void *)(0x06000000 + (base << 16) + (sz << 11));
}

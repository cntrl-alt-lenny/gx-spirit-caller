/* func_ov000_021ab13c: zero-fill state + clear bits 13..15 of two
 * I/O registers at 0x04000000 and 0x04001000 (NDS DISPCNT_A /
 * DISPCNT_B engine-control registers).
 */

extern void Fill32(unsigned int value, void *dest, int size_bytes);
extern char data_ov000_021c7450[];

void func_ov000_021ab13c(void) {
    volatile unsigned int *dispcnt_a = (volatile unsigned int *)0x04000000;
    volatile unsigned int *dispcnt_b = (volatile unsigned int *)0x04001000;
    Fill32(0, data_ov000_021c7450, 0x5c);
    *dispcnt_a &= ~0xe000u;
    *dispcnt_b &= ~0xe000u;
}

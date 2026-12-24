/* SysWork_SetMusic: insert an 8-bit field at bits 11..18 of state[0x8e8].
 * The clear-mask 0xfff807ff is loaded from a literal pool (doesn't
 * fit rotated-immediate).
 *
 * 9 ARM instructions + 1 pool word, 0x2c bytes.
 *
 * Pairs with SysWork_ClearMusic (the bit-clear variant at same offset).
 */

extern char *GetSystemWork(void);

void SysWork_SetMusic(unsigned int value) {
    int *slot = (int *)(GetSystemWork() + 0x8e8);
    *slot = (*slot & 0xfff807ff) | ((value << 24) >> 13);
}

/* Sound_SetThreadWakeup: unconditional clear of bit 3 in a global halfword;
 * if arg != 0, set the bit back. Void return.
 */

typedef struct {
    char            _pad[0x12];
    unsigned short  f_12;
} state_02038594_t;

extern state_02038594_t gSound;

void Sound_SetThreadWakeup(int flag) {
    gSound.f_12 &= ~0x8u;
    if (flag != 0) gSound.f_12 |= 0x8u;
}

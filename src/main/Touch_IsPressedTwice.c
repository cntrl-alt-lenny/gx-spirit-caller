/* Touch_IsPressedTwice: test bit1 of data_02103d74[0x28]; if set, call
 * Bits_Count(low30 of [0x20]) and return (result>=2). Else 0.
 * Bitfield read identical to matched Touch_IsPressed (bit_1).
 *
 *   ldr r0,=d74; ldr r1,[r0,#0x28]; lsl#0x1e; lsrs#0x1f; beq ret0
 *   ldr r0,[r0,#0x20]; bic r0,#0xc0000000      ; clear top 2 bits
 *   Bits_Count(r0); cmp #2; movge r0,#1; return
 */

typedef struct {
    char         _pad_00[0x20];
    unsigned int field20;          /* +0x20 */
    char         _pad_24[0x4];     /* +0x24 */
    unsigned int _b0  : 1;         /* +0x28 */
    unsigned int bit1 : 1;
    unsigned int _hi  : 30;
} state_02103d74_t;

extern state_02103d74_t data_02103d74;
extern int Bits_Count(unsigned int x);

int Touch_IsPressedTwice(void) {
    if (data_02103d74.bit1) {
        if (Bits_Count(data_02103d74.field20 & 0x3fffffff) >= 2) {
            return 1;
        }
    }
    return 0;
}

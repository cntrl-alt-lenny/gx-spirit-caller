/* func_ov011_021ca5b4: 4-bit bitfield extractor at `data_ov011_021d3f20 + 0x2a4`,
 * bits 13..16.
 *
 * Net: (x >> 13) & 0xf.
 */

typedef struct {
    char _pad[0x2a4];
    unsigned int flags_2a4;
} ov011_state_2a4_t;

extern ov011_state_2a4_t data_ov011_021d3f20;

unsigned func_ov011_021ca5b4(void) {
    return (data_ov011_021d3f20.flags_2a4 << 15) >> 28;
}

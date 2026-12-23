/* func_ov011_021cdab8: 1-bit bitfield extractor at `data_ov011_021d3f20 + 0x2ac`,
 * bit 17.
 *
 * Net: (x >> 17) & 1.
 */

typedef struct {
    char _pad[0x2ac];
    unsigned int flags_2ac;
} ov011_state_2ac_t;

extern ov011_state_2ac_t data_ov011_021d3f20;

unsigned func_ov011_021cdab8(void) {
    return (data_ov011_021d3f20.flags_2ac << 14) >> 31;
}

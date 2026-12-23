/* func_ov011_021ca5cc: 1-bit bitfield extractor at `data_ov011_021d3f20 + 0x2bc`,
 * bit 8.
 *
 * Net: (x >> 8) & 1.
 */

typedef struct {
    char _pad[0x2bc];
    unsigned int flags_2bc;
} ov011_state_2bc_t;

extern ov011_state_2bc_t data_ov011_021d3f20;

unsigned func_ov011_021ca5cc(void) {
    return (data_ov011_021d3f20.flags_2bc << 23) >> 31;
}

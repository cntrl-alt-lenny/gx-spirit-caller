/* func_ov011_021ca59c: 4-bit field clear at `data_ov011_021d3f20 + 0x2bc`.
 *
 * Pairs with ov011_021ca584's reader: this clears the 4-bit field,
 * that reads it. `0x003c0000` = bits 18..21 set.
 */

typedef struct {
    char _pad[0x2bc];
    unsigned int flags_2bc;
} ov011_state_2bc_t;

extern ov011_state_2bc_t data_ov011_021d3f20;

void func_ov011_021ca59c(void) {
    data_ov011_021d3f20.flags_2bc &= ~0x3c0000u;
}

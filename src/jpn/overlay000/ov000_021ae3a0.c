/* func_ov000_021ae3a0: 4-bit field at bits 12..15 of data_ov000_021c74ac[0x2a8].
 *
 * Same shape as func_ov000_021acd8c — see that file for the codegen note.
 */

typedef struct {
    char _pad[0x2a8];
    unsigned int field_2a8;
} ov000_758c_2a8_t;

extern ov000_758c_2a8_t data_ov000_021c74ac;

unsigned func_ov000_021ae3a0(void) {
    return (data_ov000_021c74ac.field_2a8 << 16) >> 28;
}

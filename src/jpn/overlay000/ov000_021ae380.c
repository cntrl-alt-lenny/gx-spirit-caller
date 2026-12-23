/* func_ov000_021ae380: returns 1 iff top byte of
 * `data_ov000_021c74ac[0x2a8]` equals 8.
 */

typedef struct {
    char         _pad[0x2a8];
    unsigned int field_2a8;
} ov000_758c_2a8_t;

extern ov000_758c_2a8_t data_ov000_021c74ac;

int func_ov000_021ae380(void) {
    return (data_ov000_021c74ac.field_2a8 >> 24) == 8;
}

/* func_ov000_021acda4: insert bit 0 of arg at bit 6 of
 * data_ov000_021c74ac[0x2ac].
 */

typedef struct {
    char         _pad[0x2ac];
    unsigned int field_2ac;
} ov000_758c_2ac_t;

extern ov000_758c_2ac_t data_ov000_021c74ac;

void func_ov000_021acda4(unsigned int v) {
    data_ov000_021c74ac.field_2ac =
        (data_ov000_021c74ac.field_2ac & ~0x40u) | ((v << 31) >> 25);
}

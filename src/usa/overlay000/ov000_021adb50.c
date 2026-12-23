/* func_ov000_021adb50: insert low 4 bits of arg at bits 2..5 of
 * data_ov000_021c74ac[0x2ac].
 */

typedef struct {
    char         _pad[0x2ac];
    unsigned int field_2ac;
} ov000_758c_2ac_t;

extern ov000_758c_2ac_t data_ov000_021c74ac;

void func_ov000_021adb50(unsigned int v) {
    data_ov000_021c74ac.field_2ac =
        (data_ov000_021c74ac.field_2ac & ~0x3cu) | ((v << 28) >> 26);
}

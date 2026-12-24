/* Text_SetColours: Two adjacent 4-bit field updates at bits 17-20 and 21-24.
 * C-22 adjacent-bitfield recipe.
 */

typedef union {
    unsigned int word;
    struct {
        unsigned int lo : 17;
        unsigned int f_a : 4;
        unsigned int f_b : 4;
        unsigned int hi : 7;
    } b;
} bitfield_38_t;

typedef struct {
    char         _pad0[0x4];
    unsigned int f_4;
    unsigned int f_8;
    char         _pad1[0x2c];
    bitfield_38_t f_38;
} state_02102c7c_t;

extern state_02102c7c_t gTextSettings;

void Text_SetColours(unsigned int a, unsigned int b) {
    gTextSettings.f_38.b.f_a = a;
    gTextSettings.f_38.b.f_b = b;
    gTextSettings.f_8 = a;
    gTextSettings.f_4 = b;
}

/* func_0202cda4: 3-field non-zero AND chain. Returns 1 if all 3 fields
 * are non-zero, else 0. Predicated cmp chain + predicated final return
 * (mwcc default, NOT the C-1r hybrid).
 */

typedef struct {
    int          f_0;
    char         _pad0[0x14];
    int          f_18;
    char         _pad1[0x8];
    int          f_24;
} state_0202cdf8_t;

extern state_0202cdf8_t data_0219ac68;

int func_0202cda4(void) {
    return data_0219ac68.f_0 != 0 && data_0219ac68.f_24 != 0 && data_0219ac68.f_18 != 0;
}

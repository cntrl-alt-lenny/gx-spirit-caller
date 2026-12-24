/* CardText_HasMore: 3-field non-zero AND chain. Returns 1 if all 3 fields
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

extern state_0202cdf8_t gCardText;

int CardText_HasMore(void) {
    return gCardText.f_0 != 0 && gCardText.f_24 != 0 && gCardText.f_18 != 0;
}

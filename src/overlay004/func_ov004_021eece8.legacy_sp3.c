#include "ov004_setup_digits.h"

typedef struct {
    u8 digits[4];
} DigitGroup;

extern const DigitGroup data_ov004_0220956c;    /* "255" */

/* Turns the twelve digits into an address. */
extern void func_ov004_021f7fa4(const u8 *digits, u8 *address);
/* Whether the address is one a host can have. */
extern int func_02044228(const u8 *address);

/* Whether the digits make a valid address, or a subnet mask when one is asked
 * for. */
BOOL func_ov004_021eece8(void) {
    DigitGroup max = data_ov004_0220956c;
    const u8 *group;
    int j;
    int i;
    int purpose;
    u8 address[4];

    for (i = 0; i < 4; i++) {
        group = &data_ov004_02293bbc->digits[i * 3];

        if (group[0] != ' ') {
            for (j = 0; j < 3; j++) {
                if (group[j] > max.digits[j]) {
                    return FALSE;
                }
                if (group[j] < max.digits[j]) {
                    break;
                }
            }
        }
    }
    func_ov004_021f7fa4(data_ov004_02293bbc->digits, address);
    func_ov004_021e78e0(&purpose, 0);
    if (purpose == DIGITS_SUBNET_MASK) {
        BOOL ended = FALSE;

        for (i = 0; i < 4; i++) {
            for (j = 0; j < 8; j++) {
                if (ended) {
                    if (address[i] & (1 << (7 - j))) {
                        return FALSE;
                    }
                } else if (!(address[i] & (1 << (7 - j)))) {
                    ended = TRUE;
                }
            }
        }
        return TRUE;
    }
    return func_02044228(address) ? TRUE : FALSE;
}

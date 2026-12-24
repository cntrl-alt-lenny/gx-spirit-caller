#include "ov004_wifi.h"

typedef struct {
    u8 digits[4];
} DigitGroup;

extern const DigitGroup gOv004_AddressGroupMaximum;    /* "255" */

extern int DWC_BACKUPlCheckAddress(const u8 *address);

/* Whether the digits make a valid address, or a subnet mask when one is asked
 * for. */
int Ov004_IsAddressEntryValid(void) {
    DigitGroup max = gOv004_AddressGroupMaximum;
    const u8 *group;
    int j;
    int i;
    int purpose;
    u8 address[4];

    for (i = 0; i < 4; i++) {
        group = &gOv004_AddressEntry->digits[i * 3];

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
    Ov004_ParseAddress(gOv004_AddressEntry->digits, address);
    Ov004_GetScreenArgs(&purpose, 0);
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
    return DWC_BACKUPlCheckAddress(address) ? TRUE : FALSE;
}

#include "ov004_wifi.h"

/* Check the name or key length and any required hex digits.
 * Step 1 requests the key prompt. An existing top message stays in place. */
BOOL Ov004_IsTextEntryValid(void) {
    int purpose;
    int step;
    int length;
    int i;

    Ov004_GetScreenArgs(&purpose, &step);
    if (step == 1) {
        Ov004_OpenTopMessage(MSG_WEP_KEY_NEEDED, -1, 0);
    }
    Ov004_GetScreenArgs(&purpose, &step);
    if (purpose == TEXT_PURPOSE_NAME) {
        return gOv004_TextEntry->text[0] ? TRUE : FALSE;
    }
    if (step == 1 && gOv004_TextEntry->text[0] == 0) {
        return FALSE;
    }
    length = Ov004_GetBoundedLength(gOv004_TextEntry->text, TEXT_MAX);
    switch (length) {
    case 0:
    case 5:
    case 13:
    case 16:
        return TRUE;
    case 10:
    case 26:
    case 32:
        for (i = 0; i < length; i++) {
            u8 c = gOv004_TextEntry->text[i];

            if (!(c >= '0' && c <= '9' || c >= 'A' && c <= 'F' || c >= 'a' && c <= 'f')) {
                return FALSE;
            }
        }
        return TRUE;
    default:
        return FALSE;
    }
}

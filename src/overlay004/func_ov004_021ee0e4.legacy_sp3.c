#include "ov004_setup_text.h"

/* strnlen */
extern int func_ov004_02200740(const u8 *text, int max);

/* Whether the text will do: a name must not be empty, a key must have the
 * length of one and be typed in hexadecimal if it is a long one. */
BOOL func_ov004_021ee0e4(void) {
    int purpose;
    int step;
    int length;
    int i;

    func_ov004_021e78e0(&purpose, &step);
    if (step == 1) {
        func_ov004_021e3834(0x35, -1, 0);
    }
    func_ov004_021e78e0(&purpose, &step);
    if (purpose == TEXT_PURPOSE_NAME) {
        return data_ov004_02293bb8->text[0] ? TRUE : FALSE;
    }
    if (step == 1 && data_ov004_02293bb8->text[0] == 0) {
        return FALSE;
    }
    length = func_ov004_02200740(data_ov004_02293bb8->text, TEXT_MAX);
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
            u8 c = data_ov004_02293bb8->text[i];

            if (!(c >= '0' && c <= '9' || c >= 'A' && c <= 'F' || c >= 'a' && c <= 'f')) {
                return FALSE;
            }
        }
        return TRUE;
    default:
        return FALSE;
    }
}

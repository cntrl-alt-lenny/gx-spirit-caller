#include "../game/ov002_dialog_text.h"

void Ov002_AppendDialogNumber(char *destination, int value) {
    char digits[16];
    int first = 16;
    digits[--first] = 0;
    do {
        digits[--first] = '0' + value % 10;
        value /= 10;
    } while (value != 0);
    Ov002_AppendDialogText(destination, (unsigned int)&digits[first]);
}

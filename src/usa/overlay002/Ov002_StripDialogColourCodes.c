#include "../game/ov002_dialog_text.h"

/* text is the address of a text or the number of a message. */
void Ov002_StripDialogColourCodes(char *destination, int text) {
    const char *source;
    destination[0] = 0;
    if ((unsigned int)text & DIALOG_ADDRESS_MASK) {
        source = (const char *)text;
    } else {
        source = DialogText_Get(text);
    }
    if (source == 0) {
        return;
    }
    if (*source != 0) {
        do {
            if (*source == '@' && source[1] >= '0' && source[1] <= '9') {
                source += 2;
            } else {
                *destination++= *source++;
            }
        } while (*source != 0);
    }
    *destination = 0;
}

#include "../game/ov002_dialog_text.h"

/* format and replacement are each the number of a message or the address of a text, as in
 * Ov002_AppendDialogText. */
void Ov002_FormatText(char *destination, int format, const char *replacement) {
    const char *text = (const char *)format;

    *destination = 0;
    if ((format & DIALOG_ADDRESS_MASK) == 0) {
        text = DialogText_Get(format);
    }
    if (((unsigned int)replacement & DIALOG_ADDRESS_MASK) == 0) {
        replacement = DialogText_Get((int)replacement);
    }
    if (text == 0) {
        return;
    }
    while (*text != 0) {
        if (*text == '%' && text[1] == 's') {
            *destination = 0;
            Ov002_AppendDialogText(destination, (unsigned int)replacement);
            Ov002_AppendDialogText(destination, (unsigned int)(text + 2));
            return;
        }
        *destination++= *text++;
    }
    *destination = 0;
}

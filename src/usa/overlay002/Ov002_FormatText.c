#include "../game/ov002_dialog_text.h"

void Ov002_FormatText(char *destination, const char *format, const char *replacement) {
    *destination = 0;
    if (((unsigned int)format & DIALOG_ADDRESS_MASK) == 0) {
        format = DialogText_Get((int)format);
    }
    if (((unsigned int)replacement & DIALOG_ADDRESS_MASK) == 0) {
        replacement = DialogText_Get((int)replacement);
    }
    if (format == 0) {
        return;
    }
    while (*format != 0) {
        if (*format == '%' && format[1] == 's') {
            *destination = 0;
            Ov002_AppendDialogText(destination, (unsigned int)replacement);
            Ov002_AppendDialogText(destination, (unsigned int)(format + 2));
            return;
        }
        *destination++= *format++;
    }
    *destination = 0;
}

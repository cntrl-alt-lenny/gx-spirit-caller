#include "../game/ov002_dialog_text.h"

void Ov002_FormatDialogNumber(char *destination, const char *format, int value) {
    *destination = 0;
    if (((unsigned int)format & DIALOG_ADDRESS_MASK) == 0) {
        format = DialogText_Get((int)format);
    }
    while (*format != 0) {
        if (*format == '%' && format[1] == 'd') {
            *destination = 0;
            Ov002_AppendDialogNumber(destination, value);
            Ov002_AppendDialogText(destination, (unsigned int)(format + 2));
            return;
        }
        *destination++= *format++;
    }
    *destination = 0;
}

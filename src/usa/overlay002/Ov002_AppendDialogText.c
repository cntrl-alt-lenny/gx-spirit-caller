#include "../game/ov002_dialog_text.h"
#include <runtime/string.h>

void Ov002_AppendDialogText(char *destination, unsigned int text) {
    const char *source = (const char *)text;

    if (!(text & DIALOG_ADDRESS_MASK)) {
        source = DialogText_Get(text);
    }
    strcat(destination, source);
}

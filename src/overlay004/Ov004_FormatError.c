#include "ov004_wifi_task.h"

extern const char gOv004_ErrorFormat[];     /* the text and the number */
extern const char gOv004_TextFormat[];
#define FIRST_SHOWN_CODE 10000

/* Without a text for it, fallback is shown, and without that one a general text. */
void Ov004_FormatError(char *text, int size, int code, int unused, int index, char *fallback) {
    char *message = Ov004_GetWifiText(unused, index);

    if (code < 0) {
        code = -code;
    }
    if (message != 0) {
        if (code >= FIRST_SHOWN_CODE) {
            text[OS_SNPrintf(text, size - 1, gOv004_ErrorFormat, message, code)] = 0;
            return;
        }
        text[OS_SNPrintf(text, size - 1, gOv004_TextFormat, message)] = 0;
        return;
    }
    if (fallback == 0) {
        fallback = GameText_Get(TEXT_COMMUNICATION_ERROR);
    }
    if (fallback == 0) {
        return;
    }
    if (code >= FIRST_SHOWN_CODE) {
        text[OS_SNPrintf(text, size - 1, gOv004_ErrorFormat, fallback, code)] = 0;
        return;
    }
    text[OS_SNPrintf(text, size - 1, gOv004_TextFormat, fallback)] = 0;
}

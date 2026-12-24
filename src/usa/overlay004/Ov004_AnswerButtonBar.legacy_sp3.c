#include "ov004_wifi.h"

/* Answers for the bar, as a key does; a button that was touched comes first. */
void Ov004_AnswerButtonBar(s8 result) {
    if (gOv004_ButtonBar->result == UI_BAR_NONE) {
        gOv004_ButtonBar->result = result;
    }
}

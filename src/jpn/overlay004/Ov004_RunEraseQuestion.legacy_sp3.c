#include "ov004_wifi.h"

void Ov004_RunEraseQuestion(void) {
    Ov004_ReadEraseQuestionInput();
    Ov004_UpdateEraseQuestion();
    Ov004_HandleEraseQuestionAnswer();
}

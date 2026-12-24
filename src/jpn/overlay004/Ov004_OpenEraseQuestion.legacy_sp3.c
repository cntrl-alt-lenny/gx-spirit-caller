#include "ov004_wifi.h"

extern u8 gOv004_EraseQuestionAnswer;

void Ov004_OpenEraseQuestion(void) {
    gOv004_EraseQuestionAnswer = 0;
    Ov004_LoadEraseQuestion();
    Ov004_ShowTitle(UI_TITLE_ERASE);
    Ov004_OpenTopMessage(MSG_ABOUT_ERASE, -1, 0);
    Ov004_ShowMessage(MSG_ERASE_ALL_ASK);
    Ov004_SetScreen(Ov004_FadeInEraseQuestion);
}

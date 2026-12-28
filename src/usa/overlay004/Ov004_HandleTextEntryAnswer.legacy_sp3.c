#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

void Ov004_HandleTextEntryAnswer(void) {
    UiTextQuestions messages = gOv004_TextEntryQuestions;
    int index;

    if (Ov004_IsKeyboardOpen() != 0) {
        return;
    }
    if (gOv004_TextEntry->outcome == 0) {
        Ov004_SetScreen(Ov004_LeaveTextEntry);
        return;
    }
    if (gOv004_TextEntry->outcome == 2) {
        Ov004_OpenSetupDialog(MSG_SETTINGS_INVALID, 3, 1, -1, 0);
        Ov004_SetScreen(Ov004_HandleInvalidTextDialogAnswer);
        return;
    }
    Ov004_GetScreenArgs(0, &index);
    Ov004_OpenSetupDialog(messages.ids[index], 2, 1, -1, 0);
    Ov004_SetScreen(Ov004_HandleTextEntryQuestionAnswer);
}

#include "ov004_wifi.h"

extern const UiRect gOv004_MoveConsoleNameBox;
extern u8 gOv004_MoveQuestionBroken;
extern u8 gOv004_MoveQuestionAnswer;

void Ov004_OpenMoveQuestion(void) {
    u16 name[11];
    PlayerLabel *info = Ov004_GetMoveConsole();
    UiCanvas *text = Ov004_CreateDisplayCanvas(UI_BOTTOM, UI_FONT_M);

    gOv004_MoveQuestionAnswer = 0;
    gOv004_MoveQuestionBroken = 0;
    Ov004_LoadMoveQuestion();
    MIi_CpuClear16(0, name, sizeof(name));
    MIi_CpuCopy16(info->displayName, name, info->nameChars << 1);
    Ov004_DrawTextInBox(text, gOv004_MoveConsoleNameBox.left, gOv004_MoveConsoleNameBox.top,
                        gOv004_MoveConsoleNameBox.right - gOv004_MoveConsoleNameBox.left,
                        gOv004_MoveConsoleNameBox.bottom - gOv004_MoveConsoleNameBox.top,
                        UI_TEXT_COLOR, UI_TEXT_CENTRED, name);
    Ov004_MarkCanvasDirty(text);
    Ov004_SetMoveCallback(Ov004_HandleMoveQuestionEvent);
    Ov004_SetScreen(Ov004_FadeInMoveQuestion);
}

#include "../game/ov004_setup_state.h"
#include "../game/ov004_values.h"
#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

const UiPoint gOv004_TestErrorNumberPositions[] = {
    { 98, 34 },
    { 98, 34 },
    { 61, 34 },
    { 101, 34 },
    { 108, 34 },
    { 52, 34 },
};

/* Draw the connection error screen's text: pick the message that belongs to the error code, then
 * write the code's number and the message on the text canvas of BG0. */
void Ov004_ShowTestError(void) {
    u16 number[10];
    int linkType;
    int message;
    UiCanvas *text;
    u16 *str;
    int x;
    int y;

    Ov004_GetScreenArgs(0, &linkType);

    if (gOv004_TestError >= -20099) {
        message = 0;
    } else if (gOv004_TestError >= -20100) {
        message = 2;
    } else if (gOv004_TestError >= -20101) {
        message = 19;
    } else if (gOv004_TestError >= -20107) {
        message = 2;
    } else if (gOv004_TestError >= -20108) {
        message = 18;
    } else if (gOv004_TestError >= -20109) {
        message = 2;
    } else if (gOv004_TestError >= -20110) {
        message = 3;
    } else if (gOv004_TestError >= -20999) {
        message = 2;
    } else if (gOv004_TestError >= -22999) {
        message = 0;
    } else if (gOv004_TestError >= -23999) {
        message = 19;
    } else if (gOv004_TestError >= -49999) {
        message = 0;
    } else if (gOv004_TestError >= -50002) {
        message = 7;
    } else if (gOv004_TestError >= -50003) {
        message = 5;
    } else if (gOv004_TestError >= -50098) {
        message = 0;
    } else if (gOv004_TestError >= -50099) {
        if (linkType == 2) {
            message = 5;
        } else {
            message = 7;
        }
    } else if (gOv004_TestError >= -51098) {
        message = 0;
    } else if (gOv004_TestError >= -51099) {
        if (linkType == 2) {
            message = 5;
        } else {
            message = 8;
        }
    } else if (gOv004_TestError >= -51102) {
        message = 9;
    } else if (gOv004_TestError >= -51103) {
        message = 5;
    } else if (gOv004_TestError >= -51199) {
        message = 0;
    } else if (gOv004_TestError >= -51299) {
        message = 20;
    } else if (gOv004_TestError >= -51302) {
        message = 21;
    } else if (gOv004_TestError >= -51303) {
        message = 4;
    } else if (gOv004_TestError >= -51999) {
        message = 0;
    } else if (gOv004_TestError >= -52002) {
        message = 10;
    } else if (gOv004_TestError >= -52003) {
        message = 22;
    } else if (gOv004_TestError >= -52099) {
        message = 0;
    } else if (gOv004_TestError >= -52103) {
        message = 11;
    } else if (gOv004_TestError >= -52199) {
        message = 0;
    } else if (gOv004_TestError >= -52203) {
        message = 11;
    } else if (gOv004_TestError >= -52299) {
        message = 0;
    } else if (gOv004_TestError >= -52399) {
        message = 2;
    } else if (gOv004_TestError >= -52999) {
        message = 0;
    } else if (gOv004_TestError >= -53299) {
        message = 2;
    } else {
        message = 0;
    }

    text = Ov004_CreateDisplayCanvas(UI_BOTTOM, gOv004_TestErrorFonts.values[Ov004_GetLanguage()]);
    str = Ov004_GetMessage(gOv004_Messages, message);
    swprintf(number, 8, gOv004_TestErrorFormat, -gOv004_TestError);
    y = gOv004_TestErrorNumberPositions[Ov004_GetLanguage()].y;
    x = gOv004_TestErrorNumberPositions[Ov004_GetLanguage()].x;
    Ov004_DrawSpacedText(text, x, y, 2, 10, number, 0);
    Ov004_DrawTextInBox(text, gOv004_TestErrorTextArea.x, gOv004_TestErrorTextArea.y,
                        gOv004_TestErrorTextArea.width, gOv004_TestErrorTextArea.height, 2,
                        Ov004_GetTextFlags(), str);
    Ov004_MarkCanvasDirty(text);
}

/* func_ov004_021efa98: draw the connection error screen's text: pick the
 * message that belongs to the error code, then write the code's number and
 * the message on the text canvas of BG0. */

#include "ov004_wifi.h"

typedef UiCanvas UiCanvas;

typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} TextArea;

extern const u8 data_ov004_02209358[];
extern const TextArea data_ov004_02209360;
extern const u16 data_ov004_02209368[][2];
extern const u16 data_ov004_0220936a[][2];
extern const u16 data_ov004_0220aad4[];
extern int data_ov004_02293960;

void func_ov004_021efa98(void) {
    u16 number[10];
    int linkType;
    int message;
    UiCanvas *text;
    u16 *str;
    int x;
    int y;

    func_ov004_021e76cc(0, &linkType);

    if (data_ov004_02293960 >= -20099) {
        message = 0;
    } else if (data_ov004_02293960 >= -20100) {
        message = 2;
    } else if (data_ov004_02293960 >= -20101) {
        message = 19;
    } else if (data_ov004_02293960 >= -20107) {
        message = 2;
    } else if (data_ov004_02293960 >= -20108) {
        message = 18;
    } else if (data_ov004_02293960 >= -20109) {
        message = 2;
    } else if (data_ov004_02293960 >= -20110) {
        message = 3;
    } else if (data_ov004_02293960 >= -20999) {
        message = 2;
    } else if (data_ov004_02293960 >= -22999) {
        message = 0;
    } else if (data_ov004_02293960 >= -23999) {
        message = 19;
    } else if (data_ov004_02293960 >= -49999) {
        message = 0;
    } else if (data_ov004_02293960 >= -50002) {
        message = 7;
    } else if (data_ov004_02293960 >= -50003) {
        message = 5;
    } else if (data_ov004_02293960 >= -50098) {
        message = 0;
    } else if (data_ov004_02293960 >= -50099) {
        if (linkType == 2) {
            message = 5;
        } else {
            message = 7;
        }
    } else if (data_ov004_02293960 >= -51098) {
        message = 0;
    } else if (data_ov004_02293960 >= -51099) {
        if (linkType == 2) {
            message = 5;
        } else {
            message = 8;
        }
    } else if (data_ov004_02293960 >= -51102) {
        message = 9;
    } else if (data_ov004_02293960 >= -51103) {
        message = 5;
    } else if (data_ov004_02293960 >= -51199) {
        message = 0;
    } else if (data_ov004_02293960 >= -51299) {
        message = 20;
    } else if (data_ov004_02293960 >= -51302) {
        message = 21;
    } else if (data_ov004_02293960 >= -51303) {
        message = 4;
    } else if (data_ov004_02293960 >= -51999) {
        message = 0;
    } else if (data_ov004_02293960 >= -52002) {
        message = 10;
    } else if (data_ov004_02293960 >= -52003) {
        message = 22;
    } else if (data_ov004_02293960 >= -52099) {
        message = 0;
    } else if (data_ov004_02293960 >= -52103) {
        message = 11;
    } else if (data_ov004_02293960 >= -52199) {
        message = 0;
    } else if (data_ov004_02293960 >= -52203) {
        message = 11;
    } else if (data_ov004_02293960 >= -52299) {
        message = 0;
    } else if (data_ov004_02293960 >= -52399) {
        message = 2;
    } else if (data_ov004_02293960 >= -52999) {
        message = 0;
    } else if (data_ov004_02293960 >= -53299) {
        message = 2;
    } else {
        message = 0;
    }

    text = func_ov004_021fef2c(0, data_ov004_02209358[func_ov004_021e76bc()]);
    str = func_ov004_021e7cf0(data_ov004_022938fc, message);
    func_020aecb0(number, 8, data_ov004_0220aad4, -data_ov004_02293960);
    y = data_ov004_0220936a[func_ov004_021e76bc()][0];
    x = data_ov004_02209368[func_ov004_021e76bc()][0];
    func_ov004_021fec64(text, x, y, 2, 10, number, 0);
    func_ov004_021fec2c(text, data_ov004_02209360.x, data_ov004_02209360.y, data_ov004_02209360.width,
                        data_ov004_02209360.height, 2, func_ov004_021e3710(), str);
    func_ov004_021feb4c(text);
}

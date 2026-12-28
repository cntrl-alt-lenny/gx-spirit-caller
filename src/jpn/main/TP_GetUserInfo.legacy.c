#include "../game/touch_calibration.h"

typedef struct {
    char pad[0x58];
    unsigned short a;
    unsigned short b;
    unsigned char c;
    unsigned char d;
    unsigned short e;
    unsigned short f;
    unsigned char g;
    unsigned char h;
} Hdr;

extern int TP_CalcCalibrateParam(TouchCalibration *out, unsigned short a, unsigned short b,
        unsigned short sx1, unsigned short sy1, unsigned short e, unsigned short f,
        unsigned short sx2, unsigned short sy2);

int TP_GetUserInfo(TouchCalibration *out) {
    Hdr *hdr = (Hdr *)0x027ffc80;
    unsigned short a = hdr->a;
    unsigned short b = hdr->b;
    unsigned char c = hdr->c;
    unsigned short e;
    unsigned short f;
    unsigned char d;
    unsigned char g;
    unsigned char h;

    d = hdr->d;
    e = hdr->e;
    f = hdr->f;
    g = hdr->g;
    h = hdr->h;
    if ((a == 0 && e == 0 && b == 0 && f == 0) || TP_CalcCalibrateParam(out, a, b, c, d, e, f, g,
        h) != 0) {
        out->x = 0;
        out->y = 0;
        out->dx = 0;
        out->dy = 0;
        return 1;
    }
    return 1;
}

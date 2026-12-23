#include "ov004_wifi.h"

extern int NNS_G2dCharCanvasDrawChar(CharCanvas *canvas, Font *font, int x, int y, int color, u16 character);

void func_ov004_021fed2c(CharCanvas *h, int x, int a3, int a4, u16 key, int which) {
    NNS_G2dCharCanvasDrawChar(h, &data_ov004_02293a24->fonts[which], x, a3, a4, key);
}

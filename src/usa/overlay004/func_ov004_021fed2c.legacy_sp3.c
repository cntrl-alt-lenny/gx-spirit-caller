#include "ov004_wifi.h"

extern int func_02080714(CharCanvas *canvas, Font *font, int x, int y, int color, u16 character);

void func_ov004_021fed2c(CharCanvas *h, int x, int a3, int a4, u16 key, int which) {
    func_02080714(h, &data_ov004_02293a24->fonts[which], x, a3, a4, key);
}

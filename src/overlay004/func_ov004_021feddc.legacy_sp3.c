#include "ov004_wifi.h"

extern int func_02080280(char *oam, int width, int height, int x, int y, int flag, int tile, int type);

void func_ov004_021feddc(UiCanvas *window, int x, int y, UiSprite *obj, int priority) {
    char *oam = (char *)func_ov004_021fe478(obj, 0);

    func_ov004_021fe3b8(obj, -1, 0, 0);
    func_ov004_021fe330(obj, -1, 0, 0xf);
    func_ov004_021fe1b0(obj, -1, priority);
    func_02080280(oam, window->width, window->height, x, y, 0, window->tile, 2);
}

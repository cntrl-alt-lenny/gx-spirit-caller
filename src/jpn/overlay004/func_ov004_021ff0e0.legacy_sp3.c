#include "ov004_wifi.h"

extern int func_020804c8(unsigned int x, unsigned int y);
extern void func_02080640(void *canvas, int chars, int width, int height, int bpp);

static inline int GetCharAddr(int screen, int pos)
{
    int base = screen == 1 ? 0x6600000 : 0x6400000;
    return base + (pos << 7);
}

UiCanvas *func_ov004_021ff0e0(int screen, int width, int height, int flag, int *count, int index)
{
    UiCanvas *obj;
    int pos;
    Font *entry;

    obj = func_ov004_021fe6b4(data_ov004_02293a24->pool);
    obj->width = width;
    obj->height = height;
    obj->chars = func_ov004_022002a4(screen, width * height, flag, &pos);
    obj->tile = pos;
    *count = func_020804c8(width, height);
    func_02080640(obj, GetCharAddr(screen, pos), width, height, 4);
    obj->canvas.clear(&obj->canvas, 0);
    entry = &data_ov004_02293a24->fonts[index];
    obj->text.canvas = &obj->canvas;
    obj->text.font = entry;
    obj->text.hSpace = 1;
    obj->text.vSpace = 1;
    return obj;
}

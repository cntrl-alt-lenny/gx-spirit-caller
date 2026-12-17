/* func_ov016_021b7504: redraw a card's stat panel — set its palette/name, then
 * draw the level (60cc) and the three 0..99 stat numbers (5fb0) at fixed VRAM
 * cells. arg0 is unused (the panel object is arg1). */
#include "ov016_core.h"
extern char data_02104f4c[];
extern void func_02001d68(int a);
extern char *func_020aadf8(char *dst, const char *src);
/* As defined: the text pointer is typed int there, hence (int)a4 below. */
extern void func_ov016_021b60cc(int tile, char *buffer, int text, int size);
extern void func_ov016_021b5fb0(int dst, int val);
void func_ov016_021b7504(void *a0, void *a1, int a2, char *a3, char *a4) {
    char *p = a1;
    int v;
    unsigned c;
    func_02001d68(*(unsigned char *)(p + 16));
    func_020aadf8(a4, p + 17);
    func_ov016_021b60cc((unsigned short)(a2 * 12 + 636), a3, (int)a4, 1280);
    func_02001d68((unsigned)(*(int *)(data_02104f4c + 4) << 29) >> 29);
    c = *(unsigned char *)(p + 80); if (c > 99) c = 99;
    v = a2 * 3;
    func_ov016_021b5fb0(((v + 732) << 7) + 0x6600000, c);
    c = *(unsigned char *)(p + 81); if (c > 99) c = 99;
    func_ov016_021b5fb0(((v + 733) << 7) + 0x6600000, c);
    c = *(unsigned char *)(p + 82); if (c > 99) c = 99;
    func_ov016_021b5fb0(((v + 734) << 7) + 0x6600000, c);
}

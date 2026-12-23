typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 pad[0x34];
    u16 tile;
    u8 width;
    u8 height;
} Window;

extern char *func_ov004_021fe478(void *obj, int index);
extern void func_ov004_021fe3b8(void *obj, int index, int mode, int param);
extern void func_ov004_021fe330(void *obj, int index, int mode, int palette);
extern void func_ov004_021fe1b0(void *obj, int index, int priority);
extern int func_02080280(char *oam, int width, int height, int x, int y, int flag, int tile, int type);

void func_ov004_021feddc(Window *window, int x, int y, void *obj, int priority) {
    char *oam = func_ov004_021fe478(obj, 0);

    func_ov004_021fe3b8(obj, -1, 0, 0);
    func_ov004_021fe330(obj, -1, 0, 0xf);
    func_ov004_021fe1b0(obj, -1, priority);
    func_02080280(oam, window->width, window->height, x, y, 0, window->tile, 2);
}

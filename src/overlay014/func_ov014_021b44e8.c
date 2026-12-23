/* Opens the yes/no window of the name screen: draws its text, then tiles the
 * body and the frame, and slides BG0/BG1 to the window's height. */
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u32 a, b;
    int unk8, height;
    unsigned char pad10[12];
    u32 low8 : 8;
    u32 : 24;
    unsigned char pad20[4];
    u32 : 17;
    u32 mid4 : 4;
    u32 : 11;
} state_t;
typedef struct { int mode, hit, choice, height, y, step; } Dialog;

extern state_t data_02102c90;
extern Dialog data_ov014_0223515c;
extern void func_02001d0c(state_t *p, int a, int b);
extern void func_02005088(state_t *text, char *string, char *dest, int x, int y, int size);
extern int func_020054a4(const char *text, int size);
extern char *func_0202c0c0(int id);
extern void *Vram_GetBankBaseCD(void);
extern void *func_0208e1ac(void);
extern void *func_0208e200(void);
extern void func_02094504(int value, void *dest, int size);

#define DB_DISPCNT (*(volatile u32 *)0x04001000)
#define DB_BG0OFS (*(volatile u32 *)0x04001010)
#define DB_BG1OFS (*(volatile u32 *)0x04001014)

int func_ov014_021b44e8(Dialog *p) {
    char *vram;
    int rows, tile, enable;
    u16 *map;

    func_02094504(0, &data_ov014_0223515c, sizeof(Dialog));
    func_02094504(0, func_0208e200(), 0x400);
    func_02094504(0, func_0208e1ac(), 0x400);
    vram = (char *)Vram_GetBankBaseCD();
    func_02094504(0, vram + 0x2940, 0x1c00);
    func_02001d0c(&data_02102c90, 28, 8);
    func_02005088(&data_02102c90, func_0202c0c0(0x6a8), vram + 0x2940, 2, 2, 12);
    p->height = data_02102c90.height + 20;
    p->y = p->height;
    func_02005088(&data_02102c90, func_0202c0c0(29), vram + 0x2940,
                  (112 - func_020054a4(func_0202c0c0(29), 12)) / 2, p->height, 12);
    func_02005088(&data_02102c90, func_0202c0c0(30), vram + 0x2940,
                  (112 - func_020054a4(func_0202c0c0(30), 12)) / 2 + 112, p->height, 12);
    p->height += 12;
    {
        int next, y, x;
        map = (u16 *)func_0208e200() + 34;
        next = 0x14a;
        rows = p->height / 8;
        if (p->height % 8) rows++;
        for (y = 0; y < rows; y++) {
            for (x = 0; x < 28; x++) {
                map[x] = next | 0x3000;
                next = (u16)(next + 1);
            }
            map += 32;
        }
    }
    {
        int y, x;
        u16 *border;
        border = (u16 *)func_0208e1ac() + 1;
        for (y = 0; y < rows + 2; y++) {
            for (x = 0; x < 30; x++) {
                switch (x) {
                case 0:
                    if (y == 0) tile = 0x140;
                    else if (y < rows + 1) tile = 0x143;
                    else tile = 0x146;
                    break;
                case 29:
                    if (y == 0) tile = 0x142;
                    else if (y < rows + 1) tile = 0x145;
                    else tile = 0x148;
                    break;
                default:
                    if (y == 0) tile = 0x141;
                    else if (y < rows + 1) tile = 0x144;
                    else tile = 0x147;
                    break;
                }
                border[x] = tile | 0x2000;
            }
            border += 32;
        }
    }
    p->height += 16;
    DB_BG0OFS = (p->height << 16) & 0x01ff0000;
    DB_BG1OFS = (p->height << 16) & 0x01ff0000;
    enable = (DB_DISPCNT & 0x1f00) >> 8;
    DB_DISPCNT = (DB_DISPCNT & ~0x1f00) | ((enable | 3) << 8);
    return 1;
}

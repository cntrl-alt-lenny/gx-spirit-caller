typedef unsigned char u8;
typedef unsigned short u16;

struct Obj {
    void *win;
    char pad_04[4];
    u8 name[0x20];
};

struct Rect {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
};

extern struct Obj *data_ov004_02293bb8;
extern u8 data_ov004_0220955c[];
extern u8 data_ov004_02209544[];
extern u16 data_ov004_02209548[];

/* fee74 forwards r1 to the window's callback */
extern void func_ov004_021fee74(void *win, int color);
extern void func_ov004_021fee8c(void *win, int x, int y, int w, int h, int a, int b, u16 *str);
extern void func_ov004_021fedac(void *win);

void func_ov004_021ee414(void) {
    struct Rect rect = {0, 0, 0, 0};
    u16 str[2];
    int col;
    int i;
    u8 y2;
    u8 c;

    rect.y = data_ov004_02209544[0];
    rect.w = data_ov004_02209548[0];
    rect.h = data_ov004_02209548[1];
    func_ov004_021fee74(data_ov004_02293bb8->win, 0);
    i = 0;
    y2 = data_ov004_02209544[1];
    col = i;
    str[1] = 0;
    for (; i < 0x20; i++, col++) {
        if (i == 0x10) {
            col = 0;
            rect.y = y2;
        }
        c = data_ov004_02293bb8->name[i];
        if (c == 0x20) {
            str[0] = 0xe01d;
        } else {
            str[0] = c;
        }
        rect.x = data_ov004_0220955c[col];
        func_ov004_021fee8c(data_ov004_02293bb8->win, rect.x, rect.y, rect.w, rect.h, 2, 0x480, str);
    }
    func_ov004_021fedac(data_ov004_02293bb8->win);
}

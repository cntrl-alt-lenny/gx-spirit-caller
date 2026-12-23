typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 x, y;
} Point;

typedef struct {
    u16 left, top, right, bottom;
} Rect;

typedef struct {
    void *panel;
    void *label;
    void *buttons[2];
    u8 unused10[0xc];
    u8 layout;
} Dialog;

extern Point data_ov004_02209968;
extern u8 data_ov004_02209974[];
extern u8 data_ov004_0220998c[][2];
extern Point data_ov004_022099dc[];
extern Point data_ov004_022099f4[];
extern Point data_ov004_022099f6[];
extern Point data_ov004_02209a0c[][2];
extern Dialog *data_ov004_02293c44;
extern void func_ov004_021fa2c8(void *sprite, int y);
extern void func_ov004_021fe224(void *sprite, int index, int x, int y);
extern void func_ov004_021ff544(int left, int top, int right, int bottom, Rect *rect);
extern void func_ov004_021ff6d4(int screen, int window, Rect *rect);

void func_ov004_021fa354(int y) {
    int i;
    int top, bottom;
    Rect rect;

    func_ov004_021fe224(data_ov004_02293c44->panel, -1,
                       data_ov004_022099dc[data_ov004_02293c44->layout].x, y);
    func_ov004_021fe224(data_ov004_02293c44->label, -1,
                       data_ov004_02209968.x + data_ov004_022099dc[data_ov004_02293c44->layout].x,
                       y + data_ov004_02209968.y);
    func_ov004_021fa2c8(data_ov004_02293c44->panel, y);
    func_ov004_021fa2c8(data_ov004_02293c44->label, y);

    for (i = 0; i < data_ov004_02209974[data_ov004_02293c44->layout]; i++) {
        func_ov004_021fe224(data_ov004_02293c44->buttons[i], -1,
                           data_ov004_02209a0c[data_ov004_02293c44->layout][data_ov004_0220998c[data_ov004_02293c44->layout][i]].x,
                           y + data_ov004_02209a0c[data_ov004_02293c44->layout][data_ov004_0220998c[data_ov004_02293c44->layout][i]].y - data_ov004_022099dc[data_ov004_02293c44->layout].y);
        func_ov004_021fa2c8(data_ov004_02293c44->buttons[i], y);
    }

    top = y & 0xff;
    if (top >= 192) {
        top = bottom = 0;
    } else {
        bottom = top + data_ov004_022099f6[data_ov004_02293c44->layout].x;
    }
    if (bottom > 192) {
        bottom = 192;
    }
    func_ov004_021ff544(data_ov004_022099dc[data_ov004_02293c44->layout].x, top,
                       data_ov004_022099dc[data_ov004_02293c44->layout].x +
                       data_ov004_022099f4[data_ov004_02293c44->layout].x, bottom, &rect);
    func_ov004_021ff6d4(0, 0, &rect);
}

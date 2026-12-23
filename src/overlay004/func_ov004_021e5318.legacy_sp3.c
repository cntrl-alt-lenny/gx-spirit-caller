/* func_ov004_021e5318: stylus release on the on-screen keyboard. The key under
 * the stylus is pressed only if it is the one first touched. */

typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 x;
    u16 y;
} Point;

typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} Rect;

typedef struct {
    u8 unk_000[0x11c];
    u8 pressed;
    u8 page;
    s8 touched;
    u8 unk_11f[2];
    s8 cursor;
    u8 unk_122;
    u8 canDelete;
    u8 canType;
} Keyboard;

extern const u8 data_ov004_02209010[];
extern Point data_ov004_0220901c;
extern Point data_ov004_02209020;
extern const u8 data_ov004_0220903c[];
extern Point data_ov004_02209044[];
extern Point data_ov004_0220904c;
extern Point data_ov004_02209050;
extern Point data_ov004_02209054[];
extern Point data_ov004_0220905c;
extern Point data_ov004_02209060;
extern Point data_ov004_02209064[];
extern Point data_ov004_0220906c[];
extern Rect data_ov004_02209a50;
extern const u8 *const data_ov004_0220a654[];
extern Keyboard *data_ov004_02293b1c;

extern void func_ov004_021e4934(void);
extern void func_ov004_021e4aec(int page);
extern void func_ov004_021e52a8(void);
extern void func_ov004_021e52e0(void);
extern void func_ov004_021ff510(Point *pos, Point *size, Rect *out);
extern int func_ov004_021ffb78(Rect *rect);

void func_ov004_021e5318(void) {
    Rect rect;
    Point *size;
    Point *pos;
    int i;

    data_ov004_02293b1c->pressed = 0;
    if (!func_ov004_021ffb78(&data_ov004_02209a50)) {
        return;
    }

    for (i = 0; i < 47; i++) {
        func_ov004_021ff510(&data_ov004_0220906c[i], &data_ov004_02209020, &rect);
        if (func_ov004_021ffb78(&rect)) {
            if (data_ov004_02293b1c->touched != i) {
                return;
            }
            data_ov004_02293b1c->pressed =
                data_ov004_0220a654[data_ov004_02293b1c->page][i];
            if (data_ov004_02293b1c->page == 1) {
                func_ov004_021e4aec(0);
            }
            data_ov004_02293b1c->cursor = i;
            func_ov004_021e4934();
            return;
        }
    }

    /* The first two of the four wide keys switch the page and come last. */
    size = data_ov004_02209064;
    pos = data_ov004_02209054;
    for (i = 2; i < 4; i++, size++, pos++) {
        func_ov004_021ff510(pos, size, &rect);
        if (func_ov004_021ffb78(&rect)) {
            if (data_ov004_02293b1c->touched != i + 47) {
                return;
            }
            data_ov004_02293b1c->pressed = data_ov004_0220903c[i];
            if (data_ov004_02293b1c->page == 1) {
                func_ov004_021e4aec(0);
            }
            data_ov004_02293b1c->cursor = i + 47;
            func_ov004_021e4934();
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff510(&data_ov004_02209044[i], &data_ov004_0220901c, &rect);
        if (func_ov004_021ffb78(&rect)) {
            if (data_ov004_02293b1c->touched != i + 51) {
                return;
            }
            data_ov004_02293b1c->pressed = data_ov004_02209010[i];
            data_ov004_02293b1c->cursor = i + 51;
            func_ov004_021e4934();
            return;
        }
    }

    func_ov004_021ff510(&data_ov004_0220904c, &data_ov004_0220905c, &rect);
    if (func_ov004_021ffb78(&rect)) {
        if (data_ov004_02293b1c->touched != 47) {
            return;
        }
        func_ov004_021e52e0();
        data_ov004_02293b1c->cursor = 47;
        func_ov004_021e4934();
        return;
    }

    func_ov004_021ff510(&data_ov004_02209050, &data_ov004_02209060, &rect);
    if (func_ov004_021ffb78(&rect)) {
        if (data_ov004_02293b1c->touched != 48) {
            return;
        }
        func_ov004_021e52a8();
        data_ov004_02293b1c->cursor = 48;
        func_ov004_021e4934();
    }
}

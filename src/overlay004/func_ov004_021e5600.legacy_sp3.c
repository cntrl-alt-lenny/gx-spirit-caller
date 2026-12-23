/* func_ov004_021e5600: stylus press on the on-screen keyboard. Remembers which
 * key was touched first, or -1; keys that are switched off only make the error
 * sound. */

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
    u8 unk_000[0x11e];
    s8 touched;
    u8 unk_11f[4];
    u8 canDelete;
    u8 canType;
} Keyboard;

extern Point data_ov004_0220901c;
extern Point data_ov004_02209020;
extern Point data_ov004_02209044[];
extern Point data_ov004_0220904c[];
extern Point data_ov004_0220905c[];
extern Point data_ov004_0220906c[];
extern Rect data_ov004_02209a50;
extern const int data_ov004_0220a66c[];
extern Keyboard *data_ov004_02293b1c;

extern void func_ov004_021f8be8(int sound);
extern void func_ov004_021ff510(Point *pos, Point *size, Rect *out);
extern int func_ov004_021ffc50(Rect *rect);

void func_ov004_021e5600(void) {
    Rect rect;
    int i;

    if (!func_ov004_021ffc50(&data_ov004_02209a50)) {
        return;
    }
    data_ov004_02293b1c->touched = -1;

    for (i = 0; i < 47; i++) {
        func_ov004_021ff510(&data_ov004_0220906c[i], &data_ov004_02209020, &rect);
        if (func_ov004_021ffc50(&rect)) {
            if (!data_ov004_02293b1c->canType) {
                func_ov004_021f8be8(9);
                return;
            }
            func_ov004_021f8be8(0);
            data_ov004_02293b1c->touched = i;
            return;
        }
    }

    for (i = 0; i < 4; i++) {
        func_ov004_021ff510(&data_ov004_0220904c[i], &data_ov004_0220905c[i], &rect);
        if (func_ov004_021ffc50(&rect)) {
            if ((i == 3 && !data_ov004_02293b1c->canDelete) ||
                (i == 2 && !data_ov004_02293b1c->canType)) {
                func_ov004_021f8be8(9);
                return;
            }
            func_ov004_021f8be8(data_ov004_0220a66c[i]);
            data_ov004_02293b1c->touched = i + 47;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff510(&data_ov004_02209044[i], &data_ov004_0220901c, &rect);
        if (func_ov004_021ffc50(&rect)) {
            func_ov004_021f8be8(0);
            data_ov004_02293b1c->touched = i + 51;
            return;
        }
    }
}

/* func_ov004_021e6b98: stylus release on the on-screen number pad. The key
 * under the stylus is pressed only if it is the one first touched. */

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
    u8 unk_00[0x60];
    u8 pressed;
    s8 touched;
    u8 unk_62;
    s8 cursor;
    u8 unk_64[2];
    u8 canDelete;
    u8 canType;
    u8 canConfirm;
    u8 deleteHeld;
} NumberPad;

extern const u8 data_ov004_022092e0[];
extern const u8 data_ov004_022092e4[];
extern Point data_ov004_022092e8;
extern Point data_ov004_022092f0;
extern Point data_ov004_022092f4;
extern Point data_ov004_02209318[];
extern Point data_ov004_02209320[];
extern const u8 data_ov004_02209328[];
extern Point data_ov004_02209350[];
extern Rect data_ov004_02209a50;
extern NumberPad *data_ov004_02293b20;

extern void func_ov004_021e63a0(void);
extern void func_ov004_021ff510(Point *pos, Point *size, Rect *out);
extern int func_ov004_021ffb78(Rect *rect);

void func_ov004_021e6b98(void) {
    Rect rect;
    int i;

    data_ov004_02293b20->pressed = 0;
    if (!func_ov004_021ffb78(&data_ov004_02209a50)) {
        return;
    }

    for (i = 0; i < 10; i++) {
        func_ov004_021ff510(&data_ov004_02209350[i], &data_ov004_022092e8, &rect);
        if (func_ov004_021ffb78(&rect)) {
            if (data_ov004_02293b20->touched != i) {
                return;
            }
            data_ov004_02293b20->pressed = data_ov004_02209328[i];
            data_ov004_02293b20->cursor = i;
            func_ov004_021e63a0();
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff510(&data_ov004_02209318[i], &data_ov004_022092f0, &rect);
        if (func_ov004_021ffb78(&rect)) {
            if (data_ov004_02293b20->touched != i + 10) {
                return;
            }
            data_ov004_02293b20->pressed = data_ov004_022092e4[i];
            data_ov004_02293b20->cursor = i + 10;
            func_ov004_021e63a0();
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff510(&data_ov004_02209320[i], &data_ov004_022092f4, &rect);
        if (func_ov004_021ffb78(&rect)) {
            if (data_ov004_02293b20->touched != i + 12) {
                return;
            }
            data_ov004_02293b20->pressed = data_ov004_022092e0[i];
            data_ov004_02293b20->cursor = i + 12;
            func_ov004_021e63a0();
            return;
        }
    }
}

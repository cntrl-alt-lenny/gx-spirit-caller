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
    u8 unused00[0x61];
    signed char selected;
    u8 unused62[4];
    u8 key10Enabled;
    u8 digitsEnabled;
    u8 key11Enabled;
} Keypad;

extern const Point data_ov004_022092e8;
extern const Point data_ov004_022092f0;
extern const Point data_ov004_022092f4;
extern const Point data_ov004_02209318[];
extern const Point data_ov004_02209320[];
extern const Point data_ov004_02209350[];
extern const Rect data_ov004_02209a50;
extern Keypad *data_ov004_02293b20;
extern void func_ov004_021f8be8(int);
extern void func_ov004_021ff510(const Point *, const Point *, Rect *);
extern int func_ov004_021ffc50(const Rect *);

void func_ov004_021e6d68(void) {
    Rect rect;
    int i;

    if (func_ov004_021ffc50(&data_ov004_02209a50) == 0) {
        return;
    }

    data_ov004_02293b20->selected = -1;
    for (i = 0; i < 10; i++) {
        func_ov004_021ff510(&data_ov004_02209350[i], &data_ov004_022092e8, &rect);
        if (func_ov004_021ffc50(&rect) != 0) {
            if (data_ov004_02293b20->digitsEnabled == 0) {
                func_ov004_021f8be8(9);
                return;
            }
            func_ov004_021f8be8(0);
            data_ov004_02293b20->selected = i;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff510(&data_ov004_02209318[i], &data_ov004_022092f0, &rect);
        if (func_ov004_021ffc50(&rect) != 0) {
            if ((i == 0 && data_ov004_02293b20->key10Enabled == 0) ||
                (i == 1 && data_ov004_02293b20->key11Enabled == 0)) {
                func_ov004_021f8be8(9);
                return;
            }
            func_ov004_021f8be8(0);
            data_ov004_02293b20->selected = i + 10;
            return;
        }
    }

    for (i = 0; i < 2; i++) {
        func_ov004_021ff510(&data_ov004_02209320[i], &data_ov004_022092f4, &rect);
        if (func_ov004_021ffc50(&rect) != 0) {
            func_ov004_021f8be8(0);
            data_ov004_02293b20->selected = i + 12;
            return;
        }
    }
}

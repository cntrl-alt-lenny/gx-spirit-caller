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
    u8 unused00[0x60];
    u8 action;
    signed char selected;
    u8 unused62[3];
    u8 holdFrames;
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
extern void func_ov004_021e695c(int);
extern void func_ov004_021f8be8(int);
extern void func_ov004_021ff510(const Point *, const Point *, Rect *);
extern int func_ov004_021ffcbc(const Rect *);

void func_ov004_021e69a8(void) {
    Rect rect;
    int i;

    if (func_ov004_021ffcbc(&data_ov004_02209a50) != 0) {
        for (i = 0; i < 10; i++) {
            func_ov004_021ff510(&data_ov004_02209350[i], &data_ov004_022092e8, &rect);
            if (func_ov004_021ffcbc(&rect) != 0) {
                if (data_ov004_02293b20->selected == i) {
                    func_ov004_021e695c(i);
                    goto resetHold;
                }
                goto clearSelection;
            }
        }

        for (i = 0; i < 2; i++) {
            func_ov004_021ff510(&data_ov004_02209318[i], &data_ov004_022092f0, &rect);
            if (func_ov004_021ffcbc(&rect) != 0) {
                if (data_ov004_02293b20->selected == i + 10) {
                    func_ov004_021e695c(i + 10);
                    if (i == 0) {
                        data_ov004_02293b20->holdFrames++;
                        if (data_ov004_02293b20->holdFrames >= 40) {
                            if (data_ov004_02293b20->key10Enabled == 0) {
                                func_ov004_021f8be8(9);
                                data_ov004_02293b20->selected = -1;
                            } else {
                                data_ov004_02293b20->action = 16;
                                data_ov004_02293b20->holdFrames -= 7;
                            }
                        }
                        return;
                    }
                    goto resetHold;
                }
                goto clearSelection;
            }
        }

        for (i = 0; i < 2; i++) {
            func_ov004_021ff510(&data_ov004_02209320[i], &data_ov004_022092f4, &rect);
            if (func_ov004_021ffcbc(&rect) != 0) {
                if (data_ov004_02293b20->selected == i + 12) {
                    func_ov004_021e695c(i + 12);
                    goto resetHold;
                }
                goto clearSelection;
            }
        }
    }

clearSelection:
    func_ov004_021e695c(-1);
resetHold:
    data_ov004_02293b20->holdFrames = 0;
}

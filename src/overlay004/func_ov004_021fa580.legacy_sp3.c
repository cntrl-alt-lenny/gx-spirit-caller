/* func_ov004_021fa580: pick the dialog button under the stylus or bound to a
 * key, then activate it. */

typedef unsigned char u8;
typedef signed char s8;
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
    void *window;
    void *textWindow;
    void *buttons[2];
    void *unk_10;
    void *task;
    u16 timer;
    s8 brightness;
    s8 selected;
    u8 type;
} Dialog;

extern Dialog *data_ov004_02293c44;
extern u8 data_ov004_02209974[];
extern u8 data_ov004_0220998c[][2];
extern s8 data_ov004_02209998[][2];
extern s8 data_ov004_02209999[][2];
extern Point data_ov004_022099b0[];
extern Point data_ov004_02209a0c[][2];

extern void func_ov004_021fa208(int index);
extern void func_ov004_021ff510(Point *pos, Point *size, Rect *out);
extern int func_ov004_021ffc50(Rect *rect);
extern int func_ov004_021ffd70(int keys);

void func_ov004_021fa580(void) {
    Rect rect;
    int i;

    for (i = 0; i < data_ov004_02209974[data_ov004_02293c44->type]; i++) {
        func_ov004_021ff510(
            &data_ov004_02209a0c[data_ov004_02293c44->type]
                                [data_ov004_0220998c[data_ov004_02293c44->type][i]],
            &data_ov004_022099b0[data_ov004_02293c44->type], &rect);
        if (func_ov004_021ffc50(&rect)) {
            data_ov004_02293c44->selected = i;
            break;
        }
    }

    if (func_ov004_021ffd70(1)) {
        data_ov004_02293c44->selected =
            data_ov004_02209998[data_ov004_02293c44->type][0];
    }
    if (func_ov004_021ffd70(2)) {
        data_ov004_02293c44->selected =
            data_ov004_02209999[data_ov004_02293c44->type][0];
    }

    for (i = 0; i < data_ov004_02209974[data_ov004_02293c44->type]; i++) {
        if (i == data_ov004_02293c44->selected) {
            func_ov004_021fa208(i);
            return;
        }
    }
    data_ov004_02293c44->selected = -1;
}

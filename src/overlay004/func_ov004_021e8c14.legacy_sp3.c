/* func_ov004_021e8c14: touch and key input for a two-button screen. A touch
 * on either button selects it and redraws the cursor frame; otherwise A
 * confirms, B cancels, and the d-pad moves the selection. */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 left;
    u16 top;
    u16 right;
    u16 bottom;
} TouchRect;

/* One edge of a cursor frame; each edge has its own label inside the
 * table of 8-byte frames that starts at data_ov004_02209408. */
typedef struct {
    u16 pos;
    u16 others[3];
} FrameEdge;

extern TouchRect data_ov004_022093f8[2];
extern FrameEdge data_ov004_02209408[];
extern FrameEdge data_ov004_0220940a[];
extern FrameEdge data_ov004_0220940c[];
extern FrameEdge data_ov004_0220940e[];
extern u8 data_ov004_02293b60;

extern void func_ov004_021e3690(int result);
extern void func_ov004_021e3bf8(int left, int right, int top, int bottom);
extern void func_ov004_021e89e8(int direction);
extern int func_ov004_021ffc50(TouchRect *rect);
extern int func_ov004_021ffd4c(int keys);
extern int func_ov004_021ffd70(int keys);

void func_ov004_021e8c14(void) {
    unsigned int i;

    for (i = 0; i < 2; i++) {
        if (func_ov004_021ffc50(&data_ov004_022093f8[i])) {
            func_ov004_021e3690(1);
            data_ov004_02293b60 = i;
            func_ov004_021e3bf8(data_ov004_02209408[data_ov004_02293b60].pos,
                                data_ov004_0220940c[data_ov004_02293b60].pos,
                                data_ov004_0220940a[data_ov004_02293b60].pos,
                                data_ov004_0220940e[data_ov004_02293b60].pos);
            return;
        }
    }

    if (func_ov004_021ffd70(1)) {
        func_ov004_021e3690(1);
        return;
    }
    if (func_ov004_021ffd70(2)) {
        func_ov004_021e3690(0);
        return;
    }
    if (func_ov004_021ffd4c(0x40)) {
        func_ov004_021e89e8(1);
        return;
    }
    if (func_ov004_021ffd4c(0x80)) {
        func_ov004_021e89e8(3);
        return;
    }
    if (func_ov004_021ffd4c(0x20)) {
        func_ov004_021e89e8(0);
        return;
    }
    if (func_ov004_021ffd4c(0x10)) {
        func_ov004_021e89e8(2);
    }
}

/* func_ov004_021f1b80: handle the scroll bar of the manual connection settings
 * screen. Dragging the bar moves the list to the matching position, letting go
 * snaps it to a whole line, and the arrow buttons start a task that scrolls by
 * one line, with an error sound at either end of the list. */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 attr0;
    u16 attr1;
    u16 charNo : 10;
    u16 priority : 2;
    u16 palette : 4;
} Sprite;

typedef struct BgText BgText;

typedef struct {
    void *timerTask;
    u8 timers[4];
    void *files[3];
    BgText *text;
    Sprite *sprites[7];
    Sprite *logo;
    void *snapTask;
    void *scrollTask;
    u8 unk_40;
    u8 dragDelay;
    u8 unk_42;
    u8 autoDns;
    u8 scrolled;
    u8 dragging;
    u8 atEnd;
} ScreenWork;

extern u16 data_ov004_02293bd0;
extern ScreenWork *data_ov004_02293bd4;

extern int func_0208bd88(int numer, int denom);
extern void func_ov004_021e3bb8(void);
extern void func_ov004_021f0790(void);
extern void func_ov004_021f09d8(int task, u8 *arg);
extern void func_ov004_021f0a84(int task, u8 *arg);
extern void func_ov004_021f1728(void);
extern u8 func_ov004_021f78ec(void);
extern u8 func_ov004_021f7900(void);
extern void func_ov004_021f8be8(int sound);
extern void *func_ov004_02200b60(int list, void (*func)(int, u8 *), u8 *arg, int priority);

void func_ov004_021f1b80(void) {
    int offset;

    if (data_ov004_02293bd4->snapTask != 0) {
        return;
    }
    if (data_ov004_02293bd4->dragDelay != 0) {
        data_ov004_02293bd4->dragDelay--;
    }

    switch (func_ov004_021f78ec()) {
    case 0:
        break;
    case 1:
        data_ov004_02293bd4->dragging = 1;
        break;
    case 2:
        if (data_ov004_02293bd4->dragDelay != 0) {
            break;
        }
        func_ov004_021e3bb8();
        data_ov004_02293bd0 = func_ov004_021f7900() * 145 / 55;
        func_ov004_021f1728();
        data_ov004_02293bd4->dragDelay = 4;
        break;
    case 3:
        data_ov004_02293bd4->dragging = 0;
        data_ov004_02293bd0 = func_ov004_021f7900() * 145 / 55;
        func_ov004_021f8be8(0x13);
        func_ov004_021f1728();
        offset = func_0208bd88(data_ov004_02293bd0, 29);
        if (offset == 0) {
            func_ov004_021f0790();
        } else if (offset < 16) {
            data_ov004_02293bd4->snapTask = func_ov004_02200b60(0, func_ov004_021f0a84, 0, 0x78);
        } else {
            data_ov004_02293bd4->snapTask = func_ov004_02200b60(0, func_ov004_021f09d8, 0, 0x78);
        }
        break;
    case 4:
        if (data_ov004_02293bd0 == 0) {
            if (data_ov004_02293bd4->atEnd == 0) {
                func_ov004_021f8be8(9);
                data_ov004_02293bd4->atEnd = 1;
            }
        } else {
            func_ov004_021f8be8(0x13);
            data_ov004_02293bd4->snapTask = func_ov004_02200b60(0, func_ov004_021f0a84, 0, 0x78);
        }
        break;
    case 6:
        if (data_ov004_02293bd0 == 145) {
            if (data_ov004_02293bd4->atEnd == 0) {
                func_ov004_021f8be8(9);
                data_ov004_02293bd4->atEnd = 1;
            }
        } else {
            func_ov004_021f8be8(0x13);
            data_ov004_02293bd4->snapTask = func_ov004_02200b60(0, func_ov004_021f09d8, 0, 0x78);
        }
        break;
    case 5:
    case 7:
        data_ov004_02293bd4->atEnd = 0;
        break;
    }
}

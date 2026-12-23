/* func_ov004_021ffd94: read the newest valid touch panel sample and work out
 * whether the pen is held, was just put down, was just lifted, or should
 * count as a repeated press. */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    short x, y;
    u16 touch, extra;
} Touch;

typedef struct {
    u16 x;
    u16 y;
} TouchPoint;

typedef struct {
    Touch samples[5];
    TouchPoint point;
    TouchPoint lastPoint;
    u16 keyHeld;
    u16 keyDown;
    u16 keyRepeat;
    u16 keyUp;
    u8 penHeld : 1;
    u8 penDown : 1;
    u8 penRepeat : 1;
    u8 penUp : 1;
} InputWork;

extern u8 data_ov004_02293c90;
extern InputWork *data_ov004_02293c94;

extern int func_0208bd88(int numer, int denom);
extern void func_02099c50(Touch *dst, const Touch *src);
extern unsigned int func_02099ff0(void);
extern void func_ov004_021ff55c(u16 x, u16 y, TouchPoint *point);

void func_ov004_021ffd94(void) {
    Touch touch;
    int wasHeld = data_ov004_02293c94->penHeld ? 1 : 0;
    int i;
    u8 held = 0;
    int index = func_02099ff0();
    int changed;

    data_ov004_02293c94->lastPoint = data_ov004_02293c94->point;
    for (i = 0; i < 4; i++, index = func_0208bd88(index + 4, 5)) {
        if (data_ov004_02293c94->samples[index].touch == 1 && data_ov004_02293c94->samples[index].extra == 0) {
            held = 1;
            func_02099c50(&touch, &data_ov004_02293c94->samples[index]);
            func_ov004_021ff55c(touch.x, touch.y, &data_ov004_02293c94->point);
            break;
        }
    }

    changed = held ^ wasHeld;
    data_ov004_02293c94->penDown = held & changed;
    data_ov004_02293c94->penUp = wasHeld & changed;
    data_ov004_02293c94->penHeld = held;
    data_ov004_02293c94->penRepeat = data_ov004_02293c94->penDown;

    if (held == 0) {
        data_ov004_02293c90 = 0;
        return;
    }
    data_ov004_02293c90++;
    if (data_ov004_02293c90 == 0x28) {
        data_ov004_02293c94->penRepeat = 1;
        return;
    }
    if (data_ov004_02293c90 == 0x2f) {
        data_ov004_02293c94->penRepeat = 1;
        data_ov004_02293c90 = 0x28;
    }
}

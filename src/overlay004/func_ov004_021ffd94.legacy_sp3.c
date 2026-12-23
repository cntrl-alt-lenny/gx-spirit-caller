/* func_ov004_021ffd94: read the newest valid touch panel sample and work out
 * whether the pen is held, was just put down, was just lifted, or should
 * count as a repeated press. */

#include "ov004_wifi.h"

extern u8 data_ov004_02293c90;

extern void func_02099c50(Touch *dst, const Touch *src);
extern unsigned int func_02099ff0(void);
extern void func_ov004_021ff55c(u16 x, u16 y, Point *point);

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

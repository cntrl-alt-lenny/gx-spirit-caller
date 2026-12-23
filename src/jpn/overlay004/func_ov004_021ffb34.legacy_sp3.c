/* func_ov004_021ffb34: read the newest valid touch panel sample and work out
 * whether the pen is held, was just put down, was just lifted, or should
 * count as a repeated press. */

#include "ov004_wifi.h"

extern u8 data_ov004_02293a30;

extern void func_02099b5c(Touch *dst, const Touch *src);
extern unsigned int func_02099efc(void);

void func_ov004_021ffb34(void) {
    Touch touch;
    int wasHeld = data_ov004_02293a34->penHeld ? 1 : 0;
    int i;
    u8 held = 0;
    int index = func_02099efc();
    int changed;

    data_ov004_02293a34->lastPoint = data_ov004_02293a34->point;
    for (i = 0; i < 4; i++, index = func_0208bca0(index + 4, 5)) {
        if (data_ov004_02293a34->samples[index].touch == 1 && data_ov004_02293a34->samples[index].extra == 0) {
            held = 1;
            func_02099b5c(&touch, &data_ov004_02293a34->samples[index]);
            func_ov004_021ff2fc(touch.x, touch.y, &data_ov004_02293a34->point);
            break;
        }
    }

    changed = held ^ wasHeld;
    data_ov004_02293a34->penDown = held & changed;
    data_ov004_02293a34->penUp = wasHeld & changed;
    data_ov004_02293a34->penHeld = held;
    data_ov004_02293a34->penRepeat = data_ov004_02293a34->penDown;

    if (held == 0) {
        data_ov004_02293a30 = 0;
        return;
    }
    data_ov004_02293a30++;
    if (data_ov004_02293a30 == 0x28) {
        data_ov004_02293a34->penRepeat = 1;
        return;
    }
    if (data_ov004_02293a30 == 0x2f) {
        data_ov004_02293a34->penRepeat = 1;
        data_ov004_02293a30 = 0x28;
    }
}

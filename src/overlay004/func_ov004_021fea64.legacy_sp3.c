#include "ov004_wifi.h"

void func_ov004_021fea64(UiTask *task, void *arg) {
    Fade *fade = arg;
    fade->timer++;
    if (fade->timer < fade->limit) {
        return;
    }
    fade->active = 0;
    func_ov004_02200aac(1, task);
}

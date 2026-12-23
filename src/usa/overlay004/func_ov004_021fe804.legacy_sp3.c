#include "ov004_wifi.h"

void func_ov004_021fe804(UiTask *task, void *arg) {
    UiFade *fade = arg;
    fade->frame++;
    if (fade->frame < fade->frames) {
        return;
    }
    fade->running = 0;
    func_ov004_0220084c(1, task);
}

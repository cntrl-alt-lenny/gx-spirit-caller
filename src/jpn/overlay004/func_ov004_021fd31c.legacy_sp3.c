#include "ov004_wifi.h"

void func_ov004_021fd31c(void) {
    switch (data_ov004_02293a0c->state) {
    case 0:
        break;
    case 1:
        if (data_ov004_02293a0c->request == 1) {
            data_ov004_02293a0c->request = 0;
            func_ov004_021fd778();
        } else if (data_ov004_02293a0c->request == 2) {
            data_ov004_02293a0c->request = 0;
            data_ov004_02293a0c->state = 34;
        }
        break;
    case 2:
        func_ov004_021fd204();
        break;
    case 3:
        func_ov004_021fd1e0();
        data_ov004_02293a0c->state = 4;
        break;
    case 4:
        data_ov004_02293a0c->attempts++;
        func_ov004_021fcff4();
        break;
    case 5:
    case 6:
        func_ov004_021fcff4();
        break;
    case 7:
        func_ov004_021fcfc0();
        break;
    case 8:
    case 9:
    case 10:
        func_ov004_021fcdd4();
        break;
    case 11:
        func_ov004_021fcdbc();
        break;
    case 16:
        data_ov004_02293a0c->timer = 0;
        data_ov004_02293a0c->state = 17;
        break;
    case 17:
        if (data_ov004_02293a0c->timer++ > 30) {
            func_ov004_021fcd80();
        }
        break;
    case 18:
        func_020a38f8();
        data_ov004_02293a0c->timer = 0;
        data_ov004_02293a0c->state = 22;
        break;
    case 19:
        if (data_ov004_02293a0c->timer++ > 30) {
            if (func_ov004_021fc04c() == 1) {
                func_ov004_021fb698();
                data_ov004_02293a0c->state = 20;
            }
        }
        break;
    case 21:
        func_ov004_021fb6f4();
        data_ov004_02293a0c->timer = 0;
        data_ov004_02293a0c->state = 22;
        break;
    case 22:
        if (data_ov004_02293a0c->timer++ > 30) {
            if (func_ov004_021fc04c() == 1) {
                func_ov004_021fb698();
                data_ov004_02293a0c->state = 23;
            }
        }
        break;
    case 24:
        func_ov004_021fb6f4();
        data_ov004_02293a0c->timer = 0;
        data_ov004_02293a0c->state = 25;
        break;
    case 25:
        if (data_ov004_02293a0c->timer++ > 30) {
            if (func_ov004_021fc04c() == 1) {
                func_ov004_021fb698();
                data_ov004_02293a0c->state = 26;
            }
        }
        break;
    case 27:
        func_ov004_021fb6f4();
        data_ov004_02293a0c->timer = 0;
        data_ov004_02293a0c->state = 28;
        break;
    case 28:
        if (data_ov004_02293a0c->timer++ > 30) {
            if (func_ov004_021fc04c() == 1) {
                func_ov004_021fb698();
                data_ov004_02293a0c->state = 29;
            } else if (data_ov004_02293a0c->timer % 30 == 1 &&
                       data_ov004_02293a0c->timer > 55) {
                func_ov004_021fb6f4();
            }
        }
        break;
    case 32:
        func_ov004_021fb6f4();
        data_ov004_02293a0c->timer = 0;
        data_ov004_02293a0c->state = 33;
        break;
    case 33:
        if (data_ov004_02293a0c->timer++ > 30) {
            if (func_ov004_021fc04c() == 1) {
                func_ov004_021fb698();
                data_ov004_02293a0c->state = 34;
            }
        }
        break;
    case 30:
        func_ov004_021fb6f4();
        break;
    case 34:
        break;
    }
}

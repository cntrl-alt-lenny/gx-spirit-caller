/* func_ov004_021fd254: step the sending side of the wireless program download.
 * Follows the sender's own state, watches which consoles are in each stage,
 * and once the sender has stopped, moves on to the data share. */

#include "ov004_wifi.h"

extern u16 func_ov004_021fadb0(int stage);
extern void func_ov004_021fb174(void);
extern void func_ov004_021fb190(void);
extern int func_ov004_021fb298(void);
extern void func_ov004_021fb738(const char **path, u16 channel);
extern int func_ov004_021fb8f8(void);

void func_ov004_021fd254(void) {
    switch (func_ov004_021fae0c()) {
    case 1:
        func_ov004_021fb738(&data_ov004_02293c6c->programPath, data_ov004_02293c6c->channel);
        break;
    case 2:
        if (func_ov004_021fadb0(2)) {
            data_ov004_02293c6c->state = 5;
        } else if (func_ov004_021fadb0(3) || func_ov004_021fadb0(4)) {
            data_ov004_02293c6c->state = 6;
        } else if (data_ov004_02293c6c->state == 5) {
            if (!func_ov004_021fadb0(2)) {
                data_ov004_02293c6c->state = 0xd;
            }
        }
        break;
    case 3:
        if (func_ov004_021fb298()) {
            func_ov004_021fb190();
        } else if (data_ov004_02293c6c->state == 6 || data_ov004_02293c6c->state == 7) {
            if (!func_ov004_021fadb0(3)) {
                data_ov004_02293c6c->state = 0x12;
            }
        }
        break;
    case 5:
        data_ov004_02293c6c->state = 7;
        break;
    case 7:
        func_ov004_021fb174();
        data_ov004_02293c6c->state = 1;
        break;
    case 0:
        switch (func_ov004_021fc2ac()) {
        case 3:
            break;
        case 1:
            func_ov004_021fb8f8();
            break;
        case 0:
            data_ov004_02293c6c->state = 0x1f;
            break;
        default:
            data_ov004_02293c6c->state = 0x1f;
            break;
        }
        break;
    }
}

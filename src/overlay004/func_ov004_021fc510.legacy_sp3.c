#include "ov004_wifi.h"

extern int func_0209edc8(void (*callback)(Callback *));
extern void func_ov004_021fc4e0(Callback *arg);

int func_ov004_021fc510(void) {
    int result = func_0209edc8(func_ov004_021fc4e0);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}

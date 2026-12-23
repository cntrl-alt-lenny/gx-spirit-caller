#include "ov004_wifi.h"

extern int func_0209f030(void (*callback)(Callback *));
extern void func_ov004_021fc31c(Callback *arg);

int func_ov004_021fc350(void) {
    int result;

    func_ov004_021fcc30(3);
    result = func_0209f030(func_ov004_021fc31c);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}

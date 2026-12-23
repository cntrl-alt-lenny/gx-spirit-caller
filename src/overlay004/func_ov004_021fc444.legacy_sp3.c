#include "ov004_wifi.h"

extern int func_0209f21c(void (*callback)(Callback *));
extern void func_ov004_021fc400(Callback *arg);

int func_ov004_021fc444(void) {
    int result;

    func_ov004_021fcc30(3);
    result = func_0209f21c(func_ov004_021fc400);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}

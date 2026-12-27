#include <runtime/string.h>

extern int func_02040de8(int table, int key);
extern int func_020aaddc(void *);

int func_02040d54(int arg0, int arg1, int arg2, int arg3) {
    int result1 = func_02040de8(arg0, arg1);
    if (result1 == 0) {
        return 0;
    }
    if (func_020aaddc(result1) >= arg3) {
        return 0;
    }
    strcpy(arg2, result1);
    return 1;
}

#include <runtime/string.h>

extern int data_02101274;
extern int data_0219e43c;
extern signed char *data_0219e434;
extern int data_0219e444;
extern int data_0219e430;
extern void *GsMem_ResizeBlock(void *p, int size);
extern int func_02054cd8(int, signed char *, int, int);
extern int func_020606b4(char *cur, int remaining);
extern int func_02060c1c(int);
extern void func_02060edc(void);

int GsData_ReceiveReplies(void) {
    int n;
    int used;
    if (data_02101274 == -1) return 0;
    if (data_0219e43c != 5) return 0;
    while (func_02060c1c(data_02101274)) {
        if (data_0219e444 - data_0219e430 < 128) {
            if (data_0219e444 < 256) data_0219e444 = 256;
            else data_0219e444 *= 2;
            data_0219e434 = GsMem_ResizeBlock(data_0219e434, data_0219e444 + 1);
            if (data_0219e434 == 0) return 0;
        }
        n = data_0219e430;
        n = func_02054cd8(data_02101274, data_0219e434 + n, data_0219e444 - n, 0);
        if (n <= 0) {
            func_02060edc();
            return 0;
        }
        data_0219e430 += n;
        data_0219e434[data_0219e430] = 0;
        used = func_020606b4((char *)data_0219e434, data_0219e430);
        if (used == data_0219e430) data_0219e430 = 0;
        else {
            memmove(data_0219e434, data_0219e434 + used, data_0219e430 - used);
            data_0219e430 -= used;
        }
    }
    return data_02101274 != -1;
}

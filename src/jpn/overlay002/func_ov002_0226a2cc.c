#include "../game/ov002_duel.h"

extern int func_ov002_021bc5e4(int arg0);
extern int func_ov002_021b8eec(int a0, int a1);
extern int func_ov002_021bcf50(int self);
extern int func_ov002_021de390(int arg0, int arg1, int arg2, int arg3);
extern void func_ov002_021d6f64(unsigned short arg0, unsigned short arg1);
int func_ov002_0226a2cc(int a, int b) {
    int result;
    int other;
    if (data_ov002_022cf08c.requestState == 0) {
        result = func_ov002_021bc5e4(a);
        other = 1 - a;
        if (func_ov002_021b8eec(other, b) != 0) {
            if (func_ov002_021bcf50(a) < 0) result = -1;
        }
        if (result == -1) {
            func_ov002_021de390(other, b, 1, 0);
        } else {
            func_ov002_021d6f64((unsigned char)other | ((unsigned char)b << 8), (unsigned char)a | ((unsigned char)result << 8));
        }
        data_ov002_022cf08c.replyValues[0] = result;
        data_ov002_022cf08c.requestState++;
        return 0;
    }
    return 1;
}

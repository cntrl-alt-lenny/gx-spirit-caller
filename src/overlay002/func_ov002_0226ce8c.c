#include "game/ov002_duel.h"

extern int data_ov002_022cd744[];

extern unsigned int func_ov002_0228300c(int a, int b, int c);
extern void func_ov002_021ae60c(int a, int b, int c);

int func_ov002_0226ce8c(int idx, int unused, int p) {
    unsigned short v = p;
    int lo = p & 0xff;
    int hi = (v >> 8) & 0xff;
    int n;
    unsigned int m;

    switch (data_ov002_022cf16c.requestState) {
    case 0:
        if (data_ov002_022cd744[idx] == 1) {
            data_ov002_022cf16c.dialogResult = func_ov002_0228300c(idx, unused, p);
        } else {
            func_ov002_021ae60c(0xf2, lo, hi);
        }
        data_ov002_022cf16c.requestState++;
        return 0;
    case 1:
        m = data_ov002_022cf16c.dialogResult;
        n = 1;
        if (!(m & 2)) {
            do {
                n++;
            } while (!(m & (1 << n)));
        }
        data_ov002_022cf16c.replyValues[0] = m;
        data_ov002_022cf16c.replyValues[1] = n;
        return 1;
    default:
        return 1;
    }
}

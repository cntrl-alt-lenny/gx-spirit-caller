#include "../game/ov002_duel.h"

extern int data_ov002_022cd664[];

extern int func_0202b0ac(int a0);
extern void func_ov002_021ae350(int a, const char *src);
extern int func_ov002_021f4170(int a, int b);

int func_ov002_0226a194(int a, int b, int c) {
    if (data_ov002_022cd664[a] == 1) return 1;
    if (data_ov002_022cf08c.requestState == 0) {
        switch (b) {
        case 0x1368:
        case 0x1568:
        case 0x1590:
        case 0x1593:
        case 0x15de:
        case 0x169d:
        case 0x16d3:
        case 0x1803:
        case 0x1a7e:
            func_ov002_021ae350(a, (const char *)func_0202b0ac(c));
            break;
        default:
            func_ov002_021ae350(a, (const char *)func_ov002_021f4170(b, c));
            break;
        }
        data_ov002_022cf08c.requestState++;
        return 0;
    } else {
        data_ov002_022cf08c.replyValues[0] = data_ov002_022cf08c.dialogResult;
        return 1;
    }
}

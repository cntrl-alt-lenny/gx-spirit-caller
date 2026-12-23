#include "../game/ov002_duel.h"

extern int func_020307b4(int a);
extern int func_02030538(int a);
extern int func_0202e2bc(int unused0);
extern int func_ov002_021bbdac(int arg);
extern int func_ov002_021bb82c(int player, int id);
extern int func_ov002_021bcd4c(int self, int key);
extern int func_ov002_021b3dec(int arg0, int arg1, int arg2);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int func_ov002_021ca310(int arg0, int arg1);
int func_ov002_021c3304(int a, int b, int c) {
    Ov002CardWord *p = data_ov002_022cf08c.players[b & 1].grave;
    int id = p[c].id;
    if (func_020307b4(id) == 0) return 0;
    if (func_02030538(id) != 0) {
        if (p[c].marked == 0) return 0;
        if (func_0202e2bc(id) != 0) {
            if (func_ov002_021bbdac(a) == 0) return 0;
        }
        switch (id) {
        case 0x14fc:
            if (func_ov002_021bb82c(a, 0x1414) == 0) return 0;
            break;
        case 0x1578:
            if ((data_ov002_022cf08c.players[a & 1].slots[11].flags >> 17) & 1) return 0;
            if (func_ov002_021b3dec(a, 11, 0x12f3) != 0) return 0;
            break;
        }
    } else {
        if (func_ov002_021ca360(a, id) == 0) return 0;
    }
    switch (id) {
    case 0x14b5:
    case 0x1571:
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
    case 0x17c7:
    case 0x17c8:
    case 0x1820:
        return 0;
    case 0x14d5:
        if (func_ov002_021bcd4c(a, 1) == 0) return 0;
        break;
    }
    if (func_ov002_021ca310(a, id) == 0) return 0;
    return 1;
}

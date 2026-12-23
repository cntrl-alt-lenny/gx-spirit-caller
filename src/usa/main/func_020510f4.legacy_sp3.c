#include "../game/match_record.h"

typedef struct Mgr Mgr;
extern void func_02067594(char *a0);
extern void func_02067368(Mgr *m);

void func_020510f4(char *p) {
    if (p == 0) return;
    func_02067594(p);
    if (*(int *)(p + 0xb4) != 0) return;
    switch (func_0204987c()->mode) {
    case 0:
    case 1:
        switch (*(unsigned int *)((char *)func_0204987c() + 0x198)) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
        case 11:
            func_02067368(*(Mgr **)((char *)func_0204987c() + 0x10));
            break;
        }
        break;
    case 2:
        if (func_0204987c()->state == 11) {
            func_02067368(*(Mgr **)((char *)func_0204987c() + 0x10));
        }
        break;
    }
}

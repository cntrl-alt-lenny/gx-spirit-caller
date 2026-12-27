#include <nnsys/fnd.h>

struct Func020875e0Obj {
    char _pad00[0x4];
    void *f4;
    char _pad08[0x35];
    unsigned char f3d;
};

extern char data_021a4788[];
extern void InsertPrioList(void *p);
extern void InsertPlayerList(void *a, void *p);

void SetPlayerPriority(struct Func020875e0Obj *p, int flag) {
    void *old = p->f4;
    if (old != 0) {
        NNS_FndRemoveListObject(old, p);
        p->f4 = 0;
    }
    NNS_FndRemoveListObject(data_021a4788, p);
    p->f3d = (unsigned char)flag;
    if (old != 0) {
        InsertPlayerList(old, p);
    }
    InsertPrioList(p);
}

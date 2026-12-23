/* SetPlayerPriority: cache args (r6=p, r5=flag, r4=p->f4). If p->f4 != 0,
 * detach it: NNS_FndRemoveListObject(p->f4, p) then p->f4 = 0. Always:
 * NNS_FndRemoveListObject(data_021a4788, p); store flag byte at p->f3d. If the old
 * p->f4 was non-zero, InsertPlayerList(old_f4, p). Tail: InsertPrioList(p).
 * r4 holds the ORIGINAL p->f4 across both guards (loaded once, up top).
 */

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

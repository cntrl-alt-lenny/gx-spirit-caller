#include "../game/match_record.h"

extern int func_0204bd18(void);
extern void Dwc_SetError(int a0, int a1);
extern void DwcFriends_SetPresence(int a0, void *a1, int a2);
extern int DwcFriends_FindFriendIndex(int v);
extern void func_0204f20c(void);
extern int data_020ff8e4;

typedef void (*FnPtr)(int, int, int, int, int, int);

void DwcMatch_Fail(int a0, int a1) {
    MatchRecord *obj;
    int r7, r8;
    void *saved;
    int r5v;

    obj = DwcMatch_GetWork();
    if (obj == 0) {
        return;
    }
    if (a0 == 0) {
        return;
    }
    func_0204bd18();
    Dwc_SetError(a0, a1);
    DwcFriends_SetPresence(1, &data_020ff8e4, 0);
    obj = DwcMatch_GetWork();
    r7 = (obj->mode == 2) ? 1 : 0;
    obj = DwcMatch_GetWork();
    r8 = (obj->unk204 == 0) ? 1 : 0;
    saved = DwcMatch_GetWork();
    obj = DwcMatch_GetWork();
    r5v = DwcFriends_FindFriendIndex(obj->unk204);
    obj = DwcMatch_GetWork();
    ((FnPtr)(*(void **)((char *)saved + 0x45c)))(a0, 0, r8, r7, r5v, obj->unk460);
    func_0204f20c();
}

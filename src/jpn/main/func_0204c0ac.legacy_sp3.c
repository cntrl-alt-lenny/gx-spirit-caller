#include "../game/match_record.h"

extern void DwcFriends_SetPresence(int a0, void *a1, int a2);
extern int DwcMatch_CheckGpResult(void);
extern void func_0204f20c(void);
extern int DwcFriends_FindFriendIndex(int v);
extern int data_020ff8e4;

typedef void (*FnPtr)(int, int, int, int, int, int);

void func_0204c0ac(void) {
    MatchRecord *obj;
    int r6, r7;
    void *saved;
    int a4;

    DwcFriends_SetPresence(1, &data_020ff8e4, 0);
    if (DwcMatch_CheckGpResult() != 0) {
        return;
    }
    func_0204f20c();
    obj = DwcMatch_GetWork();
    if (obj->unk204 != 0) {
        r6 = 1;
    } else {
        obj = DwcMatch_GetWork();
        if (obj->mode == 2) {
            r6 = 1;
        } else {
            r6 = 0;
        }
    }
    obj = DwcMatch_GetWork();
    if (obj->unk204 == 0) {
        r7 = 1;
    } else {
        r7 = 0;
    }
    saved = DwcMatch_GetWork();
    obj = DwcMatch_GetWork();
    a4 = DwcFriends_FindFriendIndex(obj->unk204);
    obj = DwcMatch_GetWork();
    ((FnPtr)(*(void **)((char *)saved + 0x45c)))(0, 1, r7, r6, a4, obj->unk460);
    obj = DwcMatch_GetWork();
    obj->unk1a1 = 0;
}

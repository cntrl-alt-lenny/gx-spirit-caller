extern void func_0204bd8c(void);
extern void Dwc_SetError(int a0, int a1);
extern int DwcFriends_SetPresence(int id, void *a1, char *a2);
extern void *DwcMatch_GetWork(void);
extern int DwcFriends_FindFriendIndex(int key);
extern void func_0204f280(void);
extern int data_020ff9c4;

typedef void (*FnPtr)(int, int, int, int, int, int);

void DwcMatch_Fail(int kind, int detail) {
    void *obj;
    int r7, r8;
    void *saved;
    int r5v;

    obj = DwcMatch_GetWork();
    if (obj == 0) {
        return;
    }
    if (kind == 0) {
        return;
    }
    func_0204bd8c();
    Dwc_SetError(kind, detail);
    DwcFriends_SetPresence(1, &data_020ff9c4, 0);
    obj = DwcMatch_GetWork();
    r7 = (*(unsigned char *)((char *)obj + 0x15) == 2) ? 1 : 0;
    obj = DwcMatch_GetWork();
    r8 = (*(int *)((char *)obj + 0x20c) == 0) ? 1 : 0;
    saved = DwcMatch_GetWork();
    obj = DwcMatch_GetWork();
    r5v = DwcFriends_FindFriendIndex(*(int *)((char *)obj + 0x20c));
    obj = DwcMatch_GetWork();
    ((FnPtr)(*(void **)((char *)saved + 0x464)))(kind, 0, r8, r7, r5v, *(int *)((char *)obj +
        0x468));
    func_0204f280();
}

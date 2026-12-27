extern int DwcFriends_SetPresence(int id, void *a1, char *a2);
extern int DwcMatch_CheckGpResult(int);
extern void func_0204f280(void);
extern void *DwcMatch_GetWork(void);
extern int DwcFriends_FindFriendIndex(int key);
extern int data_020ff9c4;

typedef void (*FnPtr)(int, int, int, int, int, int);

void func_0204c120(void) {
    void *obj;
    int r6, r7;
    void *saved;
    int a4;

    if (DwcMatch_CheckGpResult(DwcFriends_SetPresence(1, &data_020ff9c4, 0)) != 0) {
        return;
    }
    func_0204f280();
    obj = DwcMatch_GetWork();
    if (*(int *)((char *)obj + 0x20c) != 0) {
        r6 = 1;
    } else {
        obj = DwcMatch_GetWork();
        if (*(unsigned char *)((char *)obj + 0x15) == 2) {
            r6 = 1;
        } else {
            r6 = 0;
        }
    }
    obj = DwcMatch_GetWork();
    if (*(int *)((char *)obj + 0x20c) == 0) {
        r7 = 1;
    } else {
        r7 = 0;
    }
    saved = DwcMatch_GetWork();
    obj = DwcMatch_GetWork();
    a4 = DwcFriends_FindFriendIndex(*(int *)((char *)obj + 0x20c));
    obj = DwcMatch_GetWork();
    ((FnPtr)(*(void **)((char *)saved + 0x464)))(0, 1, r7, r6, a4, *(int *)((char *)obj + 0x468));
    obj = DwcMatch_GetWork();
    *(unsigned char *)((char *)obj + 0x1a9) = 0;
}

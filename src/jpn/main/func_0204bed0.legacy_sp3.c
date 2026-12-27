#include "../game/match_record.h"

extern int DwcFriends_FindFriendIndex(int key);
extern int DwcMatch_CheckBrowserResult(int code);
extern void func_0204c0ac(void);
extern int func_0204cf08(int, int, int);
extern int func_0204f034(int);
extern void func_0204f34c(int mode);
typedef void (*Callback)(int, int, int, int, int, int);
typedef struct {
    char pad0[0x15];
    unsigned char mode;
    char pad1[0x1ee];
    int key;
    char pad2[0x254];
    Callback callback;
    int arg;
} Context;
void func_0204bed0(int action) {
    int empty;
    Context *saved;
    int index;
    if (action == 0) {
        func_0204c0ac();
        return;
    }
    func_0204f34c(action);
    if (DwcMatch_GetWork()->mode == 2 || DwcMatch_GetWork()->mode == 3) {
        empty = DwcMatch_GetWork()->unk204 == 0;
        saved = (Context *)DwcMatch_GetWork();
        index = DwcFriends_FindFriendIndex(DwcMatch_GetWork()->unk204);
        saved->callback(0, 1, empty, 0, index, ((Context *)DwcMatch_GetWork())->arg);
        return;
    }
    if (DwcMatch_GetWork()->mode == 0) {
        if (action != 1) return;
        if (DwcMatch_CheckBrowserResult(func_0204f034(0)) != 0) return;
    } else {
        if (DwcMatch_GetWork()->mode != 1) return;
        if (action != 1) return;
        func_0204cf08(0, 0, 0);
    }
}

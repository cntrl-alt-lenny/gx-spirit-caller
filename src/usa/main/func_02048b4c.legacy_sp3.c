#include <nitro/mi.h>

typedef struct {
    char pad[0xc];
} Entry;

typedef struct {
    char _pad0[0x3c];
    void (*on_clear)(int index, int arg, int user); /* +0x3c */
    int user;                                       /* +0x40 */
} State;

extern State *gDwcFriends;

void func_02048b4c(Entry *table, int index, int arg) {
    if (gDwcFriends == 0) {
        return;
    }
    MI_CpuFill8(&table[index], 0, 0xc);
    if (gDwcFriends->on_clear != 0) {
        gDwcFriends->on_clear(index, arg, gDwcFriends->user);
    }
}

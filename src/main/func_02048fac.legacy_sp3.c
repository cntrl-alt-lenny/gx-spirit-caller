typedef struct {
    char pad[0xc];
} Entry;

typedef struct {
    int mode;                                                 /* +0x00 */
    char _pad04[0x14];
    Entry *entries;                                           /* +0x18 */
    char _pad1c[0x18];
    void (*on_info)(int index, int len, char *buf, int user); /* +0x34 */
    int info_user;                                            /* +0x38 */
    char _pad3c[0x8];
    void (*on_select)(int index, int user);                   /* +0x44 */
    int select_user;                                          /* +0x48 */
} State;

extern State *gDwcFriends;
extern int func_020498c4(int a, int b);

void func_02048fac(int index) {
    struct {
        char name[0x108];
        char info[0x108];
    } tmp;
    if (gDwcFriends->on_select != 0 && gDwcFriends->mode != 1) {
        gDwcFriends->on_select(index, gDwcFriends->select_user);
    }
    if (gDwcFriends->on_info != 0) {
        int len = func_020498c4((int)&gDwcFriends->entries[index], (int)tmp.info);
        gDwcFriends->on_info(index, len, tmp.info, gDwcFriends->info_user);
    }
}

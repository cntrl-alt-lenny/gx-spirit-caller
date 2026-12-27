typedef struct {
    int key;    /* +0x0 */
    int _f4;
    int source; /* +0x8 */
} Request;

typedef struct {
    int _f0;
    int kind;        /* +0x4 */
    char _pad8[0x100];
    char text[0x108]; /* +0x108 */
} Info;

typedef struct {
    char _pad0[0x34];
    void (*on_info)(int index, int kind, char *text, int user); /* +0x34 */
    int info_user;                                              /* +0x38 */
} State;

extern State *gDwcFriends;
extern int DwcFriends_FindFriendIndex(int key);
extern int Gp_GetBuddyStatus(int self, int index, Info *out);

void func_020491ec(int a, Request *req) {
    Info info;
    int index;
    if (gDwcFriends->on_info == 0) {
        return;
    }
    index = DwcFriends_FindFriendIndex(req->key);
    if (index == -1) {
        return;
    }
    Gp_GetBuddyStatus(a, req->source, &info);
    gDwcFriends->on_info(index, (unsigned char)info.kind, info.text, gDwcFriends->info_user);
}

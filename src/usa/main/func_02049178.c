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

extern State *data_0219dba0;
extern int func_020490ac(int key);
extern void func_02055744(int a, int source, Info *info);

void func_02049178(int a, Request *req) {
    Info info;
    int index;
    if (data_0219dba0->on_info == 0) {
        return;
    }
    index = func_020490ac(req->key);
    if (index == -1) {
        return;
    }
    func_02055744(a, req->source, &info);
    data_0219dba0->on_info(index, (unsigned char)info.kind, info.text, data_0219dba0->info_user);
}

typedef struct {
    int id; /* +0x0 */
} Request;

typedef struct {
    char _pad0[0x18];
    void *entries; /* +0x18 */
} State;

extern State *gDwcFriends;
extern void func_020484c0(void *obj, void *req, void *unused2);
extern int func_02055c70(int a, int id, int b, int c, void (*cb)(void *obj, void *req, void *unused2), int d);

void func_020492d0(int a, Request *req) {
    if (gDwcFriends->entries == 0) {
        return;
    }
    func_02055c70(a, req->id, 0, 0, func_020484c0, 0);
}

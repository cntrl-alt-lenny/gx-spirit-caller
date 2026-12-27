typedef struct {
    int id; /* +0x0 */
} Request;

typedef struct {
    char _pad0[0x18];
    void *entries; /* +0x18 */
} State;

extern State *gDwcFriends;
extern void func_0204844c(void *obj, void *req, void *unused2);
extern int Gp_RequestProfile(int pp, int buf, int b, int c, void (*cb)(void *obj, void *req,
        void *unused2), int user);

void func_0204925c(int a, Request *req) {
    if (gDwcFriends->entries == 0) {
        return;
    }
    Gp_RequestProfile(a, req->id, 0, 0, func_0204844c, 0);
}

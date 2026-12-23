typedef struct {
    int id; /* +0x0 */
} Request;

typedef struct {
    char _pad0[0x18];
    void *entries; /* +0x18 */
} State;

extern State *data_0219dba0;
extern void func_0204844c(void);
extern void func_02055bfc(int a, int id, int b, int c, void (*cb)(void), int d);

void func_0204925c(int a, Request *req) {
    if (data_0219dba0->entries == 0) {
        return;
    }
    func_02055bfc(a, req->id, 0, 0, func_0204844c, 0);
}

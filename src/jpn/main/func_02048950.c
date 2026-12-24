typedef struct {
    int field_0;
    int field_4;
} Target_t;

extern Target_t *gDwcFriends;
extern char data_020ff844[];
extern int func_02055a10(int val, int a, void *ctx);
extern int func_0204880c(int val);

int func_02048950(int a) {
    int r;
    r = func_02055a10(gDwcFriends->field_4, a, data_020ff844);
    func_0204880c(r);
    return r;
}

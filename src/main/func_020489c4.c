typedef struct {
    int field_0;
    int field_4;
} Target_t;

extern Target_t *gDwcFriends;
extern char data_020ff924[];
extern int func_02055a84(int val, int a, void *ctx);
extern int func_02048880(int val);

int func_020489c4(int a) {
    int r;
    r = func_02055a84(gDwcFriends->field_4, a, data_020ff924);
    func_02048880(r);
    return r;
}

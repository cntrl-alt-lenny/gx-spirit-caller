typedef struct {
    int field_0;
    int field_4;
} Target_t;

extern Target_t *data_0219dba0;
extern char data_020ff844[];
extern int func_02055a10(int val, int a, void *ctx);
extern void func_0204880c(int val);

int func_02048950(int a) {
    int r;
    r = func_02055a10(data_0219dba0->field_4, a, data_020ff844);
    func_0204880c(r);
    return r;
}

typedef struct {
    char _pad0[0xf4];
    int ids[1]; /* +0xf4 */
} Ctx;

extern void *func_0204987c(void);
extern void func_0204fa08(int index, int count);

int func_0204fbc4(int key, int count) {
    int i;
    if (func_0204987c() == 0) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        if (key == ((Ctx *)func_0204987c())->ids[i]) {
            func_0204fa08(i, count);
            return 1;
        }
    }
    return 0;
}

struct S307c { long long lo8; char pad[0x10]; };

extern void func_02044c10(void *p);
extern int func_02053614(void *p);
extern long long func_020536b4(void *p);

int func_02053008(char *r4) {
    struct S307c st;
    long long v;
    if (func_02053614(r4 + 0x10) == 0) {
        return 1;
    }
    func_02044c10(&st);
    if (*(int *)((char *)&st + 0x10) == 0) {
        return 0;
    }
    v = func_020536b4(r4 + 0x10);
    return st.lo8 == v;
}

/* func_0209ef3c: StyleA dd30-family (dc30 guard variant); K2=1. */
typedef struct Callback Callback;
extern int func_0209da94(int a, int b);
extern int func_0209db3c(int a0);
extern void func_0209dd68(int code, int x);
extern int func_0209dc3c(int code, int z);
int func_0209ef3c(void (*callback)(Callback *)) {
    int r = func_0209db3c((int)callback);
    if (r != 0) return r;
    func_0209dd68(1, (int)callback);
    r = func_0209dc3c(1, 0);
    return r == 0 ? 2 : r;
}

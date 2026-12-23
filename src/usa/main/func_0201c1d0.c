extern char *GetSystemWork(void);
extern int func_02019a24(int);
extern void func_02018a50(void *, void *);
extern int func_02018ca8(int);
extern int func_02018f4c(void);
extern int func_02018f5c(void);
extern void *func_ov000_021b3044(int, int, int, int);
typedef struct {
    void *result;
    char pad[0x14];
    unsigned int value : 16;
    unsigned int flags : 16;
} Object;
void func_0201c1d0(Object *obj, int kind) {
    int extra;
    int a;
    int b;
    GetSystemWork();
    obj->value = func_02019a24(kind);
    func_02018a50(obj->value, 1);
    if (kind != 0x2f) extra = 0;
    else extra = func_02018ca8(kind);
    a = func_02018f4c();
    b = func_02018f5c();
    obj->result = func_ov000_021b3044(a, b, kind, extra + 10);
}

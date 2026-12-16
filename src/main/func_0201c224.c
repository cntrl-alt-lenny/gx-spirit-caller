extern char *GetSystemWork(void);
extern int func_02019a58(int);
extern void func_02018a84(void *, void *);
extern int func_02018cdc(int);
extern int func_02018f80(void);
extern int func_02018f90(void);
extern void *func_ov000_021b3130(int, int, int, int);
typedef struct {
    void *result;
    char pad[0x14];
    unsigned int value : 16;
    unsigned int flags : 16;
} Object;
void func_0201c224(Object *obj, int kind) {
    int extra;
    int a;
    int b;
    GetSystemWork();
    obj->value = func_02019a58(kind);
    func_02018a84(obj->value, 1);
    if (kind != 0x2f) extra = 0;
    else extra = func_02018cdc(kind);
    a = func_02018f80();
    b = func_02018f90();
    obj->result = func_ov000_021b3130(a, b, kind, extra + 10);
}

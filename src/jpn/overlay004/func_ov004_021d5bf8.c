typedef struct Obj02031d0c Obj02031d0c;
/* This caller passes three arguments; the existing dispatcher definition names only the first. */
extern void *func_02031d2c(int arg, int flags, int priority);
extern void func_02034704(void *self, int n);
extern void func_02031cb8(Obj02031d0c *node);
extern unsigned long long func_02031bc8(void *node, int flags, int priority, void (*update)(char *), void (*destroy)(void));
extern void func_ov004_021d5a28(char *self);
extern void func_ov004_021d5ab0(void);
extern int func_ov004_021d5af0(void *self);

unsigned long long func_ov004_021d5bf8(void) {
    void *node;
    unsigned long long result;
    node = func_02031d2c(0x4138, 0, 0x7000000);
    if (node != 0) {
        func_02034704(node, 0x4138);
        result = func_02031bc8(node, 0, 0x7000000, func_ov004_021d5a28, func_ov004_021d5ab0);
        if (result == 0 || func_ov004_021d5af0(node) < 0) {
            func_02031cb8(node);
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}


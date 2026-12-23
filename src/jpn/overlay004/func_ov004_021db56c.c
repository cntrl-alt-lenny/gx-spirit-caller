typedef struct { int scale; int mode; int unused[2]; void *entry; } Record;
extern char data_ov004_0220b2a0[];
extern int data_ov004_02291388;
extern void func_ov004_021da908(void);
extern void func_ov004_021da634(int id);
extern void func_ov004_021daa68(void);
extern void func_ov004_021db31c(void);
extern void func_ov004_021da684(void);
extern void func_ov004_021c9fc4(Record *self, int a, int x, int y, int priority, int index);
/* The caller supplies a fourth argument although this callee does not use it. */
extern void func_ov004_021c9cf4(unsigned short *dst, unsigned short *src, int count, int flags);
static inline _Bool active(void) { return data_ov004_02291388 != 0; }
int func_ov004_021db56c(void) {
    char *b = data_ov004_0220b2a0;
    if (*(int *)(b + 0x4c) == *(int *)(b + 0x48) ) {
        if (active() == 0) {
        if (*(int *)(b + 0x3c90) != 0) {
            func_ov004_021da908();
            func_ov004_021da634(3);
        } else {
            func_ov004_021daa68();
        }
    }
    }
    func_ov004_021db31c();
    func_ov004_021c9fc4((Record *)(b + 0x5f90), 2, 0, 0, 2, 31);
    func_ov004_021da684();
    func_ov004_021c9fc4((Record *)(b + 0x5f90), 2, 228, 3, 2, *(int *)(b + 0xa0));
    func_ov004_021c9cf4((unsigned short *)0x05000638, (unsigned short *)(b + 0x5ef0), 4, 0x00600100);
    return 0;
}












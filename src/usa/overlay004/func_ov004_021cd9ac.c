typedef struct { int scale; int mode; int unused[2]; void *entry; } Record;
extern char data_ov004_0220b2a0[];
extern char data_ov004_02291388[];
extern void func_0201ca34(void);
extern void *func_0201cfdc(void);
extern int func_0201d094(void);
extern int func_0201d2f8(void);
extern void func_0201d344(void);
extern char *func_0202c06c(int id);
/* This caller supplies a fourth argument although the callee uses only three. */
extern void func_ov004_021c9cf4(void *, void *, int, int);
extern void func_ov004_021c9fc4(Record *self, int a, int x, int y, int priority, int index);
extern void func_ov004_021ca0b8(void);
extern void func_ov004_021cbe58(int id);
extern void func_ov004_021cbea4(void);
extern void func_ov004_021cc000(int);
extern void func_ov004_021cc55c(void);
extern void func_ov004_021cc89c(void);
extern void func_ov004_021cc950(void);
extern void func_ov004_021cd5e4(void);
extern int func_ov004_021cd844(void);
extern int func_ov004_021d86ac(void *, char *, int);
extern int func_ov004_021d8c6c(void *);
extern int func_ov004_021d9000(void *);

int func_ov004_021cd9ac(void) {
    char *b = data_ov004_0220b2a0;
    if (*(int *)(b + 0x54) == 0) func_0201ca34();
    if (func_ov004_021cd844() == 0 && func_0201d2f8() == 0) {
        switch (*(int *)(b + 0x54)) {
        case 0:
            func_ov004_021cbe58(0);
            if (*(int *)(b + 0x58) == 0 && *(int *)(b + 0x64) == 0) {
                func_ov004_021d86ac(data_ov004_02291388, func_0202c06c(0xd6), 0x12);
                *(int *)(b + 0x58) = 1;
            }
            *(int *)(b + 0x64) = 0;
            func_ov004_021cc89c();
            break;
        case 1:
            switch ((int)func_0201cfdc()) {
            case 0:
                if (++*(int *)(b + 0x70) >= 8) {
                    *(int *)(b + 0x70) = 0;
                    func_0201d344();
                }
                break;
            case 1:
                *(int *)(b + 0x54) = 0;
                *(int *)(b + 0x58) = 0;
                break;
            case 3: func_ov004_021cc950(); break;
            }
            if (func_0201d094() != 0) func_ov004_021cbe58(2);
            else func_ov004_021cbe58(1);
            break;
        case 2:
            switch ((int)func_0201cfdc()) {
            case 4:
                func_ov004_021cc55c();
                func_ov004_021cbe58(3);
                break;
            case 5:
                func_ov004_021cc000(0);
                ++*(int *)(b + 0x54);
                break;
            case 0: case 1: case 3:
                *(int *)(b + 0x54) = 0;
                *(int *)(b + 0x58) = 0;
                break;
            }
            break;
        case 3:
            switch ((int)func_0201cfdc()) {
            case 4: func_ov004_021cc55c(); break;
            case 5:
                switch (*(int *)(b + 0x78)) {
                case 1:
                    *(int *)(b + 0x48) = 1;
                    ++*(int *)(b + 0x54);
                    break;
                case 2:
                    *(int *)(b + 0x54) = 0;
                    *(int *)(b + 0x58) = 0;
                    break;
                }
                func_ov004_021cbe58(4);
                break;
            case 0: case 1: case 3:
                *(int *)(b + 0x54) = 0;
                *(int *)(b + 0x58) = 0;
                break;
            }
            break;
        }
    }
    func_ov004_021d8c6c(data_ov004_02291388);
    func_ov004_021ca0b8();
    func_ov004_021cd5e4();
    func_ov004_021d9000(data_ov004_02291388);
    func_ov004_021c9fc4((Record *)(b + 0x5f90), 2, 0, 0, 2, 0x1f);
    func_ov004_021cbea4();
    func_ov004_021c9fc4((Record *)(b + 0x5f90), 2, 0xe4, 3, 2, *(int *)(b + 0xa0));
    func_ov004_021c9cf4((void *)0x05000638, b + 0x5ef0, 4, 0x00600100);
    return 0;
}

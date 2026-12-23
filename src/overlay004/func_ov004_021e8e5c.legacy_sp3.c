typedef unsigned short u16;

typedef struct {
    char name[22];
} PathName;

extern const PathName data_ov004_02209418;
extern char data_ov004_0220aa28[];
extern char data_ov004_0220aa40[];
extern char data_ov004_0220aa58[];
extern void *data_ov004_02293b64;

extern void func_0208f7e8(void);
extern void func_0208ffec(void);
extern void func_0208fb28(void);
extern void func_ov004_021e3b10(char *name, void (*func)(void));
extern void *func_ov004_021e3b58(PathName *name);
extern void *func_ov004_021fdd74(void *file, int arg1, int arg2);

void func_ov004_021e8e5c(void) {
    PathName path = data_ov004_02209418;

    func_ov004_021e3b10(data_ov004_0220aa28, func_0208f7e8);
    func_ov004_021e3b10(data_ov004_0220aa40, func_0208ffec);
    func_ov004_021e3b10(data_ov004_0220aa58, func_0208fb28);
    data_ov004_02293b64 = func_ov004_021fdd74(func_ov004_021e3b58(&path), 0, 4);

    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}

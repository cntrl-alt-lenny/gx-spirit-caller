typedef unsigned short u16;

typedef struct {
    char text[0x16];
} Ov004Path_021f4f98;

typedef struct {
    void *unk_00;
} Ov004State_021f4f98;

extern Ov004Path_021f4f98 data_ov004_02209704;
extern char data_ov004_0220af00[];
extern char data_ov004_0220af14[];
extern char data_ov004_0220af2c[];
extern char data_ov004_0220af44[];
extern Ov004State_021f4f98 *data_ov004_02293bf4;

/* callback targets; only their addresses are used here */
extern void func_0208ff1c(void);
extern void func_0208f7e8(void);
extern void func_0208ffec(void);
extern void func_0208fb28(void);
extern void func_ov004_021e3b10(char *name, void (*load)(void));
extern void *func_ov004_021e3b58(void *path);
extern void *func_ov004_021fdd74(void *path, int *size, int align);
extern void func_ov004_021ff890(int screen, int planes);

void func_ov004_021f4f98(void)
{
    Ov004Path_021f4f98 path = data_ov004_02209704;

    func_ov004_021e3b10(data_ov004_0220af00, func_0208ff1c);
    func_ov004_021e3b10(data_ov004_0220af14, func_0208f7e8);
    func_ov004_021e3b10(data_ov004_0220af2c, func_0208ffec);
    func_ov004_021e3b10(data_ov004_0220af44, func_0208fb28);
    data_ov004_02293bf4->unk_00 = func_ov004_021fdd74(func_ov004_021e3b58(&path), 0, 4);
    func_ov004_021ff890(1, 0x10);
    *(volatile u16 *)0x04001008 = (*(volatile u16 *)0x04001008 & ~3) | 3;
    *(volatile u16 *)0x0400100a = (*(volatile u16 *)0x0400100a & ~3) | 3;
    *(volatile u16 *)0x0400000a = (*(volatile u16 *)0x0400000a & ~3) | 3;
    *(volatile u16 *)0x0400000c = (*(volatile u16 *)0x0400000c & ~3) | 3;
}

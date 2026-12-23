typedef unsigned char u8;

typedef struct {
    int unk0;
    void *unk4;
    u8 pad8[0x22];
    u8 unk2a;
} Ov004Obj_02293bb8;

extern Ov004Obj_02293bb8 *data_ov004_02293bb8;
extern char data_ov004_0220ac4c[];

extern void func_0208ff1c(void);
extern void func_ov004_021e37f0(void);
extern void func_ov004_02200310(void *p);
extern void func_ov004_021feff8(int a);
extern void func_ov004_021e3b10(void *name, void (*cb)(void));
extern void func_ov004_021ff834(int a, int b);
extern void func_ov004_021e78e0(int *a, int *b);
extern void func_ov004_021e7944(int a, int b);
extern void func_ov004_021e7908(int a, int b);
extern void func_ov004_021e7958(void (*cb)(void));
extern void func_ov004_021edf74(void);
extern void func_ov004_021f26e8(void);
extern void func_ov004_021f6318(void);
extern void func_ov004_021ff92c(Ov004Obj_02293bb8 **p);

void func_ov004_021ee524(void)
{
    int a;
    int b;

    func_ov004_021e37f0();
    func_ov004_02200310(data_ov004_02293bb8->unk4);
    func_ov004_021feff8(0);
    func_ov004_021e3b10(data_ov004_0220ac4c, func_0208ff1c);
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x15);
    func_ov004_021e78e0(&a, &b);
    if (b == 0) {
        func_ov004_021e7944(2, 1);
        func_ov004_021e7908(0, a);
        func_ov004_021e7958(func_ov004_021f26e8);
    } else if (data_ov004_02293bb8->unk2a == 0) {
        func_ov004_021e7944(0, 1);
        func_ov004_021e7908(1, 0);
        func_ov004_021e7958(func_ov004_021edf74);
    } else {
        func_ov004_021e7944(0, 0);
        func_ov004_021e7908(0, 1);
        func_ov004_021e7958(func_ov004_021f6318);
    }
    func_ov004_021ff92c(&data_ov004_02293bb8);
}

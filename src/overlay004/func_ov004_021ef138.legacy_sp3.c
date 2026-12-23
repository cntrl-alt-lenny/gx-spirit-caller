typedef struct {
    unsigned char pad_00[4];
    void *unk_04;
} Ov004State;

typedef void (*LoadFunc)(void);

extern Ov004State *data_ov004_02293bbc;
extern char data_ov004_0220acbc[];

extern void func_0208ff1c(void);
extern void func_ov004_021e37f0(void);
extern void func_ov004_02200310(void *p);
extern void func_ov004_021feff8(int a);
extern void func_ov004_021e3b10(const char *path, LoadFunc load);
extern void func_ov004_021ff834(int a, int b);
extern void func_ov004_021e78e0(int *status, int *linkType);
extern void func_ov004_021e7944(int a, int b);
extern void func_ov004_021e7908(int a, int b);
extern void func_ov004_021e7958(void (*func)(void));
extern void func_ov004_021f26e8(void);
extern void func_ov004_021ff92c(void **block);

void func_ov004_021ef138(void) {
    int status;

    func_ov004_021e37f0();
    func_ov004_02200310(data_ov004_02293bbc->unk_04);
    func_ov004_021feff8(0);
    func_ov004_021e3b10(data_ov004_0220acbc, func_0208ff1c);
    func_ov004_021ff834(1, 1);
    func_ov004_021ff834(0, 0x15);
    func_ov004_021e78e0(&status, 0);
    if (status >= 3) {
        status++;
    }
    func_ov004_021e7944(2, 1);
    func_ov004_021e7908(0, status + 3);
    func_ov004_021e7958(func_ov004_021f26e8);
    func_ov004_021ff92c((void **)&data_ov004_02293bbc);
}

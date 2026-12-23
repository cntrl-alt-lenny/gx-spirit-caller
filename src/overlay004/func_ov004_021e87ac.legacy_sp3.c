typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern const char *const data_ov004_0220a8f8[];
extern const char data_ov004_0220a910[];
extern const char data_ov004_0220a920[];
extern const char data_ov004_0220a934[];
extern const char data_ov004_0220a948[];
extern const char data_ov004_0220a95c[];
extern const char data_ov004_0220a970[];
extern const char data_ov004_0220a988[];
extern const char data_ov004_0220a9a0[];
extern const char data_ov004_0220a9b8[];
extern const char data_ov004_0220a9d0[];
extern const char data_ov004_0220a9e8[];
extern const char data_ov004_0220aa00[];
extern const char data_ov004_0220aa14[];
extern void *data_ov004_02293b5c;
extern void func_0208f7e8(void *a, int b, u32 c);
extern void func_0208f850(void *a, int b, u32 c);
extern void func_0208fb90(void *a, int b, u32 c);
extern void func_0208fd30(void *src, int off, u32 len);
extern void func_0208fd90(void *src, u32 off, u32 len);
extern void func_0208feb4(void *a, int b, u32 n);
extern void func_0208ff1c(void *a, int b, u32 n);
extern void func_0208ff84(void *a, int b, u32 n);
extern void func_0208ffec(void *src, int off, unsigned int n);
extern void func_ov004_021e3910(void);
/* The transfer callbacks take (source, offset, size) with signed or unsigned offsets. */
extern void func_ov004_021e3b10(const char *, void (*)());
extern char *func_ov004_021e3b58(const char *);
extern void func_ov004_021e3dc0(void);
extern void func_ov004_021e3ed8(void);
extern int func_ov004_021e7898(u32);
extern int func_ov004_021e78b8(void);
extern u8 func_ov004_021e78d0(void);
extern void func_ov004_021e7958(void (*)(void));
extern void *func_ov004_021e7f50(const char *);
extern void func_ov004_021e7fc8(void);
extern void func_ov004_021e8768(void);
extern void func_ov004_021f8b28(void);
extern void func_ov004_021fe8e4(int, const char *);
extern void func_ov004_021ff890(int, u32);

void func_ov004_021e87ac(void) {
    func_ov004_021f8b28();
    func_ov004_021e7fc8();
    func_ov004_021e3dc0();
    func_ov004_021e3ed8();
    func_ov004_021e3910();

    if (func_ov004_021e78d0() == 1 && func_ov004_021e7898(2) != 0) {
        data_ov004_02293b5c = func_ov004_021e7f50(data_ov004_0220a910);
    } else {
        data_ov004_02293b5c = func_ov004_021e7f50(data_ov004_0220a8f8[func_ov004_021e78d0()]);
    }

    func_ov004_021fe8e4(1, func_ov004_021e3b58(data_ov004_0220a920));
    func_ov004_021fe8e4(0, func_ov004_021e3b58(data_ov004_0220a934));
    func_ov004_021e3b10(data_ov004_0220a948, func_0208f850);
    func_ov004_021e3b10(data_ov004_0220a95c, func_0208ff84);
    func_ov004_021e3b10(data_ov004_0220a970, func_0208fd30);
    func_ov004_021e3b10(data_ov004_0220a988, func_0208feb4);
    func_ov004_021e3b10(data_ov004_0220a9a0, func_0208f7e8);
    func_ov004_021e3b10(data_ov004_0220a9b8, func_0208ffec);
    func_ov004_021e3b10(data_ov004_0220a9d0, func_0208fd90);
    func_ov004_021e3b10(data_ov004_0220a9e8, func_0208ff1c);
    switch (func_ov004_021e78b8()) {
    case 0:
        func_ov004_021e3b10(data_ov004_0220aa00, func_0208fb90);
        break;
    case 1:
        func_ov004_021e3b10(data_ov004_0220aa14, func_0208fb90);
        break;
    }

    *(u16 *)0x0400100a = (*(u16 *)0x0400100a & ~3) | 3;
    *(u16 *)0x0400000a = (*(u16 *)0x0400000a & ~3) | 3;
    *(u16 *)0x0400000a = (*(u16 *)0x0400000a & ~3) | 3;
    func_ov004_021ff890(1, 2);
    func_ov004_021ff890(0, 2);
    func_ov004_021e7958(func_ov004_021e8768);
}

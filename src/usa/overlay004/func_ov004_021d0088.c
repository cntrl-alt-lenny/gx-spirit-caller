typedef unsigned int u32;
typedef struct {
    u32 a, b;
    unsigned char pad8[0x14];
    struct { u32 low8:8; u32:24; };
    unsigned char pad20[4];
    struct { u32:17; u32 mid4:4; u32:11; };
} state_t;
typedef struct { int a; unsigned int mode:3; unsigned int rest:29; } Config;
typedef struct { u32 a,b; } Dims02001e94;
typedef struct { int kind; char text[0x20]; int scale, step; char rest[0x10]; } Message;
extern state_t data_02102bb0;
extern Config data_02104e6c;
extern char data_ov004_02209b9c[];
extern char *func_0202c8e8(void);
extern void func_0202c96c(int active);
extern void func_02001d48(int arg);
extern void func_02001cec(state_t *p, int a, int b);
extern char *func_0202c06c(int id);
extern char *func_0208de24(void);
extern char *func_0208e0e4(void);
extern void func_02094410(int value, void *dst, unsigned int size);
extern int func_02005488(char *a, int b);
extern void func_02004f3c(int a, char *b, int c, int d, int e, int f);
extern void func_02001e74(Dims02001e94 *p, unsigned short *dst, int val, int shift);
extern int OS_SPrintf(char *dst, const char *fmt, ...);
/* Fill32's assembly definition has a void placeholder; its actual ABI takes three arguments. */
extern void Fill32(int value, void *dest, int size);
extern char *func_020aad04(char *dst, const char *src);
extern int func_02022b20(Message *p);
extern void func_0202cc50(int a);
void func_ov004_021d0088(int value) {
    int active = value != 0;
    if (active != *(int *)func_0202c8e8()) {
        func_0202c96c(active);
        if (active == 0) {
            char *text;
            char *vram;
            int width;
            func_02001d48(data_02104e6c.mode);
            func_02001cec(&data_02102bb0, 0x20, 2);
            text = func_0202c06c(0x3ca);
            vram = func_0208de24();
            func_02094410(0, func_0208e0e4(), 0x600);
            func_02094410(0, vram + 0x220, 0x800);
            width = func_02005488(text, 0xc);
            func_02004f3c((int)&data_02102bb0, text, (int)(vram + 0x220), 0x80 - width / 2, 4, 0xc);
            func_02001e74((Dims02001e94 *)&data_02102bb0, (unsigned short *)(func_0208e0e4() + 0x4c0), 0x11, 0xf);
        }
        {
            u32 enabled = (*(volatile u32 *)0x04000000 & 0x1f00) >> 8;
            *(volatile u32 *)0x04000000 = (*(volatile u32 *)0x04000000 & ~0x1f00) | ((enabled | 2) << 8);
        }
    }
    if (*(int *)func_0202c8e8() == 0) return;
    if (value != ((int *)func_0202c8e8())[1]) {
        char buf[0x20];
        Message msg;
        OS_SPrintf(buf, data_ov004_02209b9c, value);
        Fill32(0, &msg, 0x3c);
        func_020aad04(msg.text, buf);
        msg.scale = 0x10000;
        msg.step = 0x1000;
        func_02022b20(&msg);
    }
    func_0202cc50(value);
}




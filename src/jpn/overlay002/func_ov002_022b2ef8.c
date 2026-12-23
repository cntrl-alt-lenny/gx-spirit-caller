extern char data_02104acc[];
extern char data_02103fcc[];
extern int func_0208ce70(void);
extern int func_0208ce5c(void);
extern void func_0208d7d8(int);
extern void func_0201d56c(int arg0, int arg1);
extern void func_ov002_022b3060(char *);
extern void func_ov002_022b3184(char *, int, int);
extern void func_ov002_022b32f0(char *, int);
extern void func_ov002_022b3304(char *, int);
/* The original caller also supplies a third argument, 1. */
extern void func_ov002_022b3494(void *self, int kind, int flag);
#define DISP (*(volatile unsigned int *)0x04000000)
void func_ov002_022b2ef8(char *o, int enabled) {
    unsigned int planes;
    *(int *)(o + 4) = enabled;
    *(int *)(o + 0x64) = *(unsigned short *)(data_02104acc + 0x52) == 0;
    if (*(int *)o == 0) return;
    if (enabled) {
        planes = (DISP & 0x1f00) >> 8;
        DISP = (DISP & ~0x1f00) | ((planes & ~0x1e) << 8);
        func_0208ce70();
        func_0208ce5c();
        func_0208d7d8(0x60);
        DISP = (DISP & 0xffcfffef) | 0x10;
        func_0201d56c(4, 0);
        func_ov002_022b3060(o);
        func_ov002_022b3184(o, 0, *(int *)(o + 0x34));
        func_ov002_022b3184(o, 1, *(int *)(o + 0x38));
        func_ov002_022b32f0(o, *(int *)(o + 0xc));
        func_ov002_022b3304(o, *(int *)(o + 0x10));
        if (*(int *)(o + 0x68)) {
            func_ov002_022b3494(o, *(int *)(data_02103fcc + 0xb9c), 1);
        }
        planes = (DISP & 0x1f00) >> 8;
        DISP = (DISP & ~0x1f00) | ((planes | 0x10) << 8);
    } else {
        func_0208ce70();
        func_0208ce5c();
        planes = (DISP & 0x1f00) >> 8;
        DISP = (DISP & ~0x1f00) | ((planes & ~0x1e) << 8);
        DISP &= ~0xe000;
        *(volatile unsigned short *)0x04000050 = 0;
    }
}



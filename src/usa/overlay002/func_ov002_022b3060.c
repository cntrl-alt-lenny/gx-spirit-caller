typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct { void *file; int f4, f8, fc; short f10, f12; unsigned short f14; char tail[0x12]; } Config;
typedef struct { const char *name; int offset; } Entry;
extern Entry data_ov002_022ca680[];
extern char data_02103fcc[], data_ov002_022cc988[];
extern void *func_02006bf0(const char *, int, int);
extern void Task_Invoke(void *p);
extern int func_0201d428(Obj *o);
extern void *func_0201d6e4(void *self);
extern int func_0201e564(Config *);
extern int func_02034734(void);
extern void func_0208fca8(void *, int, unsigned int);
void func_ov002_022b3060(char *self) {
    Config cfg;
    int count = 11;
    int i;
    void *file;
    int index;
    int enabled;
    if (func_02034734() != 2) count--;
    for (i = 0; i < count; i++) {
        file = func_02006bf0(data_ov002_022ca680[i].name, 4, 0);
        func_0201d428((Obj *)&cfg);
        cfg.f14 = (cfg.f14 & ~0xf) | 4;
        cfg.fc = data_ov002_022ca680[i].offset;
        cfg.file = file;
        cfg.f10 = -(i > 0);
        func_0201e564(&cfg);
        Task_Invoke(file);
    }
    enabled = 1;
    if (*(int *)(data_02103fcc + 0xb88) != 1 && *(int *)(data_02103fcc + 0xb88) != 2) enabled = 0;
    if (enabled) {
        file = func_02006bf0(data_ov002_022cc988, 4, 0);
        if (*(int *)(data_02103fcc + 0xb88) == 2) index = 3;
        else index = *(int *)(data_02103fcc + 0xb90);
        func_0208fca8((char *)func_0201d6e4(file) + index * 0x100, 0x3380, 0x100);
        Task_Invoke(file);
    }
}


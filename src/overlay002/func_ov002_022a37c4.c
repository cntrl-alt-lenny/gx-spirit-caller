typedef struct {
    void *task;
    int f4;
    int f8;
    int fc;
    unsigned short f10;
    unsigned short f12;
    unsigned short flags;
    unsigned short f16;
    unsigned int f18;
    unsigned int a : 8;
    unsigned int b : 8;
    unsigned char pad[8];
} Obj;
extern int GraphicsLoad_Init(Obj *o);
extern int GraphicsLoad_Run(Obj *o);
extern void *File_Load(void *entry, int a, int b);
extern void Task_Invoke(void *p);
extern char data_ov002_022cbe40[];
extern char data_ov002_022cbe58[];
void func_ov002_022a37c4(int *p) {
    Obj x;
    Obj y;
    void *task;
    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    task = File_Load(data_ov002_022cbe40, 4, 0);
    GraphicsLoad_Init(&x);
    x.task = task;
    x.f8 = -1;
    x.fc = -1;
    x.flags = (x.flags & ~0xf) | 7;
    x.flags |= 0x10;
    x.f18 = (x.f18 & ~0x1c000) | 0x8000;
    x.f10 = 0x200;
    GraphicsLoad_Run(&x);
    GraphicsLoad_Init(&x);
    x.f8 = -1;
    x.fc = -1;
    x.flags = (x.flags & ~0xf) | 8;
    x.flags |= 0x10;
    x.f18 = (x.f18 & ~0x1c000) | 0xc000;
    x.task = task;
    x.f10 = 0x200;
    GraphicsLoad_Run(&x);
    Task_Invoke(x.task);
    task = File_Load(data_ov002_022cbe58, 4, 0);
    GraphicsLoad_Init(&y);
    unsigned int flags = y.flags;
    y.f8 = -1;
    y.fc = -1;
    y.flags = (flags & ~0xf) | 9;
    y.flags |= 0x10;
    y.f18 &= ~0x1c000;
    y.task = task;
    y.f10 = 0xe00;
    GraphicsLoad_Run(&y);
    Task_Invoke(y.task);
}






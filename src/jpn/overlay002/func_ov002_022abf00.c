typedef struct {
    void *task;
    int f4;
    int f8;
    int fc;
    short f10;
    short f12;
    unsigned short flags;
    char pad16[6];
    unsigned int a : 8;
    unsigned int b : 8;
    char tail[8];
} Obj;
typedef struct { int resource; int value; } Entry;
extern Entry data_ov002_022cc564[];
extern int GraphicsLoad_Init(Obj *o);
extern void *File_Load(int resource, int heap, int flag);
extern int GraphicsLoad_Run(Obj *o);
extern void Task_Invoke(void *p);
void func_ov002_022abf00(void *menu) {
    Obj obj;
    unsigned int i;
    for (i = 0; i < 14; i++) {
        GraphicsLoad_Init(&obj);
        obj.task = File_Load(data_ov002_022cc564[i].resource, 4, 0);
        obj.flags = (obj.flags & ~0xf) | 9;
        obj.fc = data_ov002_022cc564[i].value;
        obj.f10 = -1;
        GraphicsLoad_Run(&obj);
        Task_Invoke(obj.task);
    }
}

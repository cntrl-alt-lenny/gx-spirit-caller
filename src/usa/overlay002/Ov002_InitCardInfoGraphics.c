typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct {
 void *task; int f4; int src; int dst;
 short size; unsigned short f12; unsigned short flags; unsigned short f16;
 unsigned int mode; char tail[0xc];
} Desc;
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(Desc *load);
extern void Task_Invoke(void *block);
extern char data_ov002_022cc324[], gOv002_CardInfoNumberFont0Path[], data_ov002_022cc358[],
        gOv002_NumFont2Path[], data_ov002_022cc388[];

void Ov002_InitCardInfoGraphics(void *unused0) {
    Desc first, second, third, fourth, fifth;

    void *task;
    *(volatile unsigned int *)0x04001010 = 0;
    *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & ~3) | 3;
    *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & 0x43) |
            0x1c80;
    task = File_Load(data_ov002_022cc324, 4, 0);
    GraphicsLoad_Init((Obj *)&first);
    first.task = task;
    first.src = -1;
    first.dst = -1;
    first.flags = (first.flags & ~15) | 5;
    first.flags |= 0x10;
    first.mode &= ~0x1c000;
    first.size = 0;
    GraphicsLoad_Run(&first);
    Task_Invoke(task);
    task = File_Load(gOv002_CardInfoNumberFont0Path, 4, 0);
    GraphicsLoad_Init((Obj *)&second);
    second.flags = (second.flags & ~15) | 5;
    second.task = task;
    second.src = -1;
    second.dst = 0x2440;
    second.flags |= 0x10;
    second.mode &= ~0x1c000;
    second.size = 0x200;
    GraphicsLoad_Run(&second);
    Task_Invoke(task);
    task = File_Load(data_ov002_022cc358, 4, 0);
    GraphicsLoad_Init((Obj *)&third);
    third.task = task;
    third.src = -1;
    third.dst = -1;
    third.flags = (third.flags & ~15) | 5;
    third.flags |= 0x10;
    third.mode &= ~0x1c000;
    third.size = 0x400;
    GraphicsLoad_Run(&third);
    Task_Invoke(task);
    task = File_Load(gOv002_NumFont2Path, 4, 0);
    GraphicsLoad_Init((Obj *)&fourth);
    fourth.flags = (fourth.flags & ~15) | 5;
    fourth.src = -1;
    fourth.dst = -1;
    fourth.flags |= 0x10;
    fourth.mode &= ~0x1c000;
    fourth.size = 0x600;
    fourth.task = task;
    GraphicsLoad_Run(&fourth);
    Task_Invoke(task);
    task = File_Load(data_ov002_022cc388, 4, 0);
    GraphicsLoad_Init((Obj *)&fifth);
    fifth.flags = (fifth.flags & ~15) | 5;
    fifth.task = task;
    fifth.src = -1;
    fifth.dst = 0x2240;
    fifth.flags |= 0x10;
    fifth.mode &= ~0x1c000;
    fifth.size = 0x800;
    GraphicsLoad_Run(&fifth);
    Task_Invoke(task);
}

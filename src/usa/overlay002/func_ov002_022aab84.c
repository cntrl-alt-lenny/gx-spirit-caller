typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct {
 void *task; int f4; int src; int dst;
 short size; unsigned short f12; unsigned short flags; unsigned short f16;
 unsigned int mode; char tail[0xc];
} Desc;
extern void *File_Load(void *, int, int);
extern int GraphicsLoad_Init(Obj *o);
extern int GraphicsLoad_Run(Desc *);
extern void Task_Invoke(void *p);
extern char data_ov002_022cc324[], data_ov002_022cc340[], data_ov002_022cc358[], data_ov002_022cc370[], data_ov002_022cc388[];
void func_ov002_022aab84(int unused0) {
 Desc a,b,c,d,e;
 void *task;
 *(volatile unsigned int *)0x04001010 = 0;
 *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & ~3) | 3;
 *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & 0x43) | 0x1c80;
 task=File_Load(data_ov002_022cc324,4,0);
 GraphicsLoad_Init((Obj *)&a);
 a.task=task;
 a.src=-1;
 a.dst=-1;
 a.flags=(a.flags & ~15)|5;
  a.flags |= 0x10;
 a.mode &= ~0x1c000;
 a.size=0;
 GraphicsLoad_Run(&a);
 Task_Invoke(task);
 task=File_Load(data_ov002_022cc340,4,0);
 GraphicsLoad_Init((Obj *)&b);
 b.flags=(b.flags & ~15)|5;
 b.task=task;
 b.src=-1;
 b.dst=0x2440;
 b.flags |= 0x10;
 b.mode &= ~0x1c000;
 b.size=0x200;
 GraphicsLoad_Run(&b);
 Task_Invoke(task);
 task=File_Load(data_ov002_022cc358,4,0);
 GraphicsLoad_Init((Obj *)&c);
 c.task=task;
 c.src=-1;
 c.dst=-1;
 c.flags=(c.flags & ~15)|5;
 c.flags |= 0x10;
 c.mode &= ~0x1c000;
 c.size=0x400;
 GraphicsLoad_Run(&c);
 Task_Invoke(task);
 task=File_Load(data_ov002_022cc370,4,0);
 GraphicsLoad_Init((Obj *)&d);
 d.flags=(d.flags & ~15)|5;
 d.src=-1;
 d.dst=-1;
 d.flags |= 0x10;
 d.mode &= ~0x1c000;
 d.size=0x600;
 d.task=task;
 GraphicsLoad_Run(&d);
 Task_Invoke(task);
 task=File_Load(data_ov002_022cc388,4,0);
 GraphicsLoad_Init((Obj *)&e);
 e.flags=(e.flags & ~15)|5;
 e.task=task;
 e.src=-1;
 e.dst=0x2240;
 e.flags |= 0x10;
 e.mode &= ~0x1c000;
 e.size=0x800;
 GraphicsLoad_Run(&e);
 Task_Invoke(task);
}









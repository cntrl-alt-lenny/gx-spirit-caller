#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct { void *task; int f4, f8, fc; short f10; unsigned short f12, flags, f16; int f18; char tail[12]; } Desc;
typedef struct { int f0, a[3], pad[3], b[3], f28, f2c; } Self;
extern char data_ov002_022cc688[], data_ov002_022cc6a0[], data_ov002_022cc670[];
extern void *data_ov002_022ca3c0[], *data_ov002_022ca3b8[];
extern int gTextPalette[];
extern void *File_Load(void *, int, int);
extern int GraphicsLoad_Init(Obj *o);
extern int GraphicsLoad_Run(Desc *o);
extern void Task_Invoke(void *p);
void func_ov002_022ae678(Self *self) {
 int i;
 void *task;
 Desc a;
 Desc b;
 char name[32];
 Desc c;
 Desc d;
 unsigned int j;
 int dest;
 self->f2c = -1;
 for (i=0; i<3; i++) { self->a[i]=self->b[i]=-1; }
 task=File_Load(data_ov002_022cc688,4,0);
 GraphicsLoad_Init((Obj *)&a);
 a.task=task;
 a.flags=(a.flags & ~0xf)|9;
 a.fc=0x5880;
 a.f10=0x20;
 GraphicsLoad_Run(&a);
 Task_Invoke(task);
 task=File_Load(data_ov002_022cc6a0,4,0);
 GraphicsLoad_Init((Obj *)&b);
 b.task=task;
 b.flags=(b.flags & ~0xf)|9;
 b.fc=0x3b00;
 b.f10=0xc0;
 GraphicsLoad_Run(&b);
 Task_Invoke(task);
 dest=0x5f80;
 for(j=0;j<5;j++) {
  OS_SPrintf(name,data_ov002_022cc670,data_ov002_022ca3c0[j]);
  task=File_Load(name,4,0);
  GraphicsLoad_Init((Obj *)&c);
  c.task=task;
  c.flags=(c.flags & ~0xf)|9;
  c.fc=dest;
  c.f10=-1;
  GraphicsLoad_Run(&c);
  Task_Invoke(task);
  dest+=0x800;
 }
 MIi_CpuCopyFast(gTextPalette,(int *)0x050006e0,0x20);
 for(j=0;j<2;j++) {
  task=File_Load(data_ov002_022ca3b8[j],4,0);
  GraphicsLoad_Init((Obj *)&d);
  d.flags=(d.flags & ~0xf)|9;
  d.task=task;
  d.fc=-1;
  d.flags|=0x10;
  d.f10=(j+2)<<9;
  GraphicsLoad_Run(&d);
  Task_Invoke(task);
 }
}




#include <nitro/g2.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { int pad[2]; u32 flags; int padc[9]; int row; int pad2[24]; int area; } Self;
typedef struct { void *task; int f4; int src; int dst; short size; u16 f12; unsigned short flags:4; unsigned short bit4:1; unsigned short rest:11; unsigned int a:7; unsigned int b:7; unsigned int c:3; unsigned int r:15; char tail[0x0c]; } Desc;
extern char data_ov002_022cbbb0[], data_ov002_022cbbcc[];
extern void *File_Load(void *, int, int);
extern void Task_Invoke(void *);
typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
extern int GraphicsLoad_Init(Obj *o);
extern int GraphicsLoad_Run(Desc *);
void func_ov002_022a0544(Self *self) {
 Desc d;
 int screen;
 int i, j, k;
 GraphicsLoad_Init((Obj *)&d);
 void *t = File_Load(data_ov002_022cbbb0, 4, 0);
 d.task = t;
 d.flags = 8;
 d.a = 4;
 d.b = self->row;
 screen = 0xa040;
 d.dst = screen;
 d.c = 7;
 d.size = 0x800;
 d.bit4 = 1;
 GraphicsLoad_Run(&d);
 Task_Invoke(d.task);
 GraphicsLoad_Init((Obj *)&d);
 d.task = File_Load(data_ov002_022cbbcc, 4, 0);
 d.flags = 8;
 d.src = (int)&self->area;
 d.dst = screen + 0x1800;
 d.c = 7;
 d.size = 0x800;
 d.bit4 = 1;
 GraphicsLoad_Run(&d);
 Task_Invoke(d.task);
 for (i = 0; i < 7; i++) {
  int offset = i * 4;
  int x = 4 + i * 4;
  if ((self->flags >> i) & 1) {
   for (j = 0; j < 4; j++) {
    for (k = 0; k < 4; k++) {
     u16 *map = (u16 *)G2S_GetBG3ScrPtr();
     int tile = k + offset + 0x2e1 + j * 24;
     u32 col = k + x;
     u32 y = self->row + j;
     (map + (y << 5))[col] = tile | 0x4000;
    }
   }
  }
 }
}

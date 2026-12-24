#include <nitro/mi.h>
#include <nitro/g2.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { int pad[2]; u32 flags; int padc[9]; int row; } Self;
typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct { void *task; int f4; int src; int dst; short size; u16 f12; unsigned short flags:4; unsigned short rest:12; char tail[0x12]; } Desc;
extern char data_ov002_022cbbe8[], data_ov002_022cbc04[];
extern void *File_Load(void *, int, int);
extern void Task_Invoke(void *);
extern int GraphicsLoad_Init(Obj *);
extern int GraphicsLoad_Run(Desc *);
void func_ov002_022a06e4(Self *self) {
 u32 d[10];
 int row = self->row;
 u16 *map;
 int tile;
 int i;
 tile=row*26+1;
 map=(u16 *)((char *)G2S_GetBG2ScrPtr()+(row<<6));
 MIi_CpuClearFast(0,map,(18-row)<<6);
 GraphicsLoad_Init((Obj *)&d);
 (*(void **)d)=File_Load(data_ov002_022cbbe8,4,0);
 (*(u16 *)((char *)d+0x14))=((*(u16 *)((char *)d+0x14)) & ~15)|7;
 d[2]=-1;
 (*(short *)((char *)d+0x10))=-1;
 d[3]=tile<<6;
 GraphicsLoad_Run((Desc *)d);
 Task_Invoke((*(void **)d));
 GraphicsLoad_Init((Obj *)&d);
 (*(void **)d)=File_Load(data_ov002_022cbc04,4,0);
 (*(u16 *)((char *)d+0x14))=((*(u16 *)((char *)d+0x14)) & ~15)|7;
 d[2]=-1;
 (*(short *)((char *)d+0x10))=-1;
 d[3]=(tile+92)<<6;
 GraphicsLoad_Run((Desc *)d);
 Task_Invoke((*(void **)d));
 map+=6;
 for(i=0;i<20;i++) {
  int value=(tile+(((~self->flags >> (i+1))&1)*92))|0x2000;
  u16 *p=map+(i/10)*64+(i%10)*2;
  p[0]=value;
  p[1]=value+1;
  p[32]=value+2;
  p[33]=value+3;
  tile+=4;
 }
}






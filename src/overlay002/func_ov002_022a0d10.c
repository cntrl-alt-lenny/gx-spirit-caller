#include <nitro/mi.h>
#include <nitro/g2.h>

typedef struct { int pad0[12]; int row; char pad34[0x60]; int f94[16], fd4[16], f114[16]; } Self;
typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct {
 void *task; int f4; int f8; int fc;
 short f10; unsigned short f12;
 unsigned short f14;
 unsigned short f16;
 unsigned int f18;
 char tail[0xc];
} Desc;
extern char data_ov002_022cbd84[];
extern char data_ov002_022cbda0[];
extern void *File_Load(void *, int, int);
extern int GraphicsLoad_Init(Obj *o);
extern int GraphicsLoad_Run(Desc *);
extern void Task_Invoke(void *p);
void func_ov002_022a0d10(Self *self, int count) {
 int i;
 int base;
 int screen;
 int dest;
 unsigned int d[10];
 GraphicsLoad_Init((Obj *)&d);
 (*(void **)d)=File_Load(data_ov002_022cbd84,4,0);
 d[2]=(int)self+0x94;
 screen=0xc440;
 d[3]=screen;
 (*(unsigned short *)((char *)d+0x14))=((*(unsigned short *)((char *)d+0x14)) & ~0xf)|8;
 d[6]=(d[6] & ~0x1c000)|0x1c000;
 (*(short *)((char *)d+0x10))=0x600;
 (*(unsigned short *)((char *)d+0x14))=(*(unsigned short *)((char *)d+0x14))|0x10;
 GraphicsLoad_Run((Desc *)d);
 Task_Invoke((*(void **)d));
 GraphicsLoad_Init((Obj *)&d);
 (*(void **)d)=File_Load(data_ov002_022cbda0,4,0);
 (*(unsigned short *)((char *)d+0x14))=((*(unsigned short *)((char *)d+0x14)) & ~0xf)|9;
 screen+=0x540;
 d[3]=screen;
 (*(short *)((char *)d+0x10))=-1;
 GraphicsLoad_Run((Desc *)d);
 Task_Invoke((*(void **)d));
 base=self->row+2;
 MIi_CpuCopyFast((int *)(self->f94),(int *)((char *)G2S_GetBG3ScrPtr()+(base<<6)),0x40);
 for(i=0;i<count;i++) {
  dest=(char *)G2S_GetBG3ScrPtr()+((base+1+i)<<6);
  MIi_CpuCopyFast(self->fd4,(int *)dest,0x40);
 }
 dest=(char *)G2S_GetBG3ScrPtr()+((base+1+i)<<6);
 MIi_CpuCopyFast(self->f114,(int *)dest,0x40);
}
















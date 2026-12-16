typedef struct { int x,y,z; } Vec;
typedef struct {
 char pad[0x20]; void *task_handle; char pad24[8];
 int f_2c,f_30,f_34; char pad38[8]; int f_40;
} state_t;
struct State {
 char pad[0x214]; void *handle; int unused218; int x,y;
 char pad224[8]; int result; char pad230[0x24]; int f254; int oldx;
 char pad25c[0xc]; int f268; int unused26c; unsigned flags;
 char pad274[0x2c]; state_t *obj;
};
extern struct State data_ov011_021d403c;
extern struct { char pad[0x254]; int f254; int oldx; char pad25c[0xc]; int f268; char pad26c[0x40]; unsigned flags; char pad2b0[0x2c]; void *obj; } data_ov011_021d4000;
extern void func_ov011_021d2c8c(int *,int,int);
extern void func_ov011_021d2ca8(state_t *,int,int);
extern void func_ov011_021d2c94(int *,int *,int *);
extern void func_ov011_021d2d04(char *,int *,int *);
extern unsigned int func_ov011_021d2d18(void *);
extern void func_ov011_021d2d28(void *);
extern int func_ov011_021d2d3c(void *);
extern void func_ov011_021d2d44(void *,int,int *,int *);
extern void func_ov000_021b36f4(void *,int);
extern void func_ov000_021b3754(void *,Vec,int);
/* This caller supplies only two arguments to the four-argument definition. */
extern int func_ov002_021b3774();
/* The original consumes the value left by this routine. */
extern int func_ov011_021cd700(void);
void func_ov011_021cd940(int *pos) {
 struct State *s=&data_ov011_021d403c;
 void *obj=data_ov011_021d4000.obj;
 int count,i;
 Vec start,mid,end;
 data_ov011_021d4000.flags &= ~0x20000;
 data_ov011_021d4000.f254=0;
 data_ov011_021d4000.f268=0;
 if(data_ov011_021d4000.oldx==pos[0] && s->y==pos[1]) return;
 func_ov011_021d2c8c((int *)s->obj,s->x,s->y);
 func_ov011_021d2ca8(s->obj,pos[0],pos[1]);
 func_ov011_021d2d28(obj);
 if(!func_ov011_021d2d18(obj)) return;
 s->flags |= 0x20000;
 count=func_ov011_021d2d3c(obj);
 switch(count) { case 1: case 2: {
  func_ov000_021b36f4(&s->handle,3);
  func_ov011_021d2c94(obj,&start.x,&start.y);
  func_ov011_021d2d04(obj,&end.x,&end.y);
  start.z=0; end.z=0; mid.z=0;
  mid.x=(start.x+end.x)>>1;
  mid.y=(start.y+end.y)>>1;
  func_ov000_021b3754(s->handle,start,0x1000);
  func_ov000_021b3754(s->handle,mid,0x1000);
  func_ov000_021b3754(s->handle,end,0x1000);
 } break; default: {
  Vec p;
  func_ov000_021b36f4(&s->handle,count);
  for(i=0;i<count;i++) {
   if(i==count-1) func_ov011_021d2d04(obj,&p.x,&p.y);
   else if(i==0) func_ov011_021d2c94(obj,&p.x,&p.y);
   else {
    func_ov011_021d2d44(obj,i,&p.x,&p.y);
    p.x=((p.x<<4)+8)<<12;
    p.y=((p.y<<4)+8)<<12;
   }
   p.z=0;
   func_ov000_021b3754(s->handle,p,0x1000);
  }
 }
 }
 func_ov002_021b3774(s->handle,1);
 s->result=func_ov011_021cd700();
}



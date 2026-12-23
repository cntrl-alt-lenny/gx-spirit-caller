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
extern struct State data_ov011_021d3f5c;
extern struct { char pad[0x254]; int f254; int oldx; char pad25c[0xc]; int f268; char pad26c[0x40]; unsigned flags; char pad2b0[0x2c]; void *obj; } data_ov011_021d3f20;
extern void func_ov011_021d2b9c(int *,int,int);
extern void func_ov011_021d2bb8(state_t *,int,int);
extern void func_ov011_021d2ba4(int *,int *,int *);
extern void func_ov011_021d2c14(char *,int *,int *);
extern unsigned int func_ov011_021d2c28(void *);
extern void func_ov011_021d2c38(void *);
extern int func_ov011_021d2c4c(void *);
extern void func_ov011_021d2c54(void *,int,int *,int *);
extern void func_ov000_021b3608(void *,int);
extern void func_ov000_021b3668(void *,Vec,int);
extern void func_ov000_021b3688(void *context, int mode);
extern int func_ov011_021cd63c(void);
void func_ov011_021cd87c(int *pos) {
 struct State *s=&data_ov011_021d3f5c;
 void *obj=data_ov011_021d3f20.obj;
 int count,i;
 Vec start,mid,end;
 data_ov011_021d3f20.flags &= ~0x20000;
 data_ov011_021d3f20.f254=0;
 data_ov011_021d3f20.f268=0;
 if(data_ov011_021d3f20.oldx==pos[0] && s->y==pos[1]) return;
 func_ov011_021d2b9c((int *)s->obj,s->x,s->y);
 func_ov011_021d2bb8(s->obj,pos[0],pos[1]);
 func_ov011_021d2c38(obj);
 if(!func_ov011_021d2c28(obj)) return;
 s->flags |= 0x20000;
 count=func_ov011_021d2c4c(obj);
 switch(count) { case 1: case 2: {
  func_ov000_021b3608(&s->handle,3);
  func_ov011_021d2ba4(obj,&start.x,&start.y);
  func_ov011_021d2c14(obj,&end.x,&end.y);
  start.z=0; end.z=0; mid.z=0;
  mid.x=(start.x+end.x)>>1;
  mid.y=(start.y+end.y)>>1;
  func_ov000_021b3668(s->handle,start,0x1000);
  func_ov000_021b3668(s->handle,mid,0x1000);
  func_ov000_021b3668(s->handle,end,0x1000);
 } break; default: {
  Vec p;
  func_ov000_021b3608(&s->handle,count);
  for(i=0;i<count;i++) {
   if(i==count-1) func_ov011_021d2c14(obj,&p.x,&p.y);
   else if(i==0) func_ov011_021d2ba4(obj,&p.x,&p.y);
   else {
    func_ov011_021d2c54(obj,i,&p.x,&p.y);
    p.x=((p.x<<4)+8)<<12;
    p.y=((p.y<<4)+8)<<12;
   }
   p.z=0;
   func_ov000_021b3668(s->handle,p,0x1000);
  }
 }
 }
 func_ov000_021b3688(s->handle,1);
 s->result=func_ov011_021cd63c();
}



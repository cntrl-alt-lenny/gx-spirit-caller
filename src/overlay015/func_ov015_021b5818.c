typedef struct { unsigned int control; char pad[0x68]; unsigned short brightness; } Display;
typedef unsigned short u16;
typedef struct { int index; u16 first,last,previous,start,end,saved; int pad10,active; } State;
typedef struct { char pad0[8]; int mode,state,trigger; void (*callback)(int); int target; short rectX,rectY; u16 rectW,rectH; } Widget;
extern void func_0207ed94(State *s);
extern void func_0207ec68(State *s);
extern int func_0207f05c(State *,void *,u16);
/* The definition takes (rng, dst) only. This caller also has the list start in
 * r2 at the call; passing it as a third argument is inferred from that. The
 * calls in func_ov015_021b52c4 do not pass it. */
extern int func_ov015_021b405c(void *rng,char **dst,char *entries);
extern int func_ov015_021b2924(Widget *self,void *rngArg,int arg2);
extern int func_020b3870(int,int);
extern void func_0208c884(u16 *a0,int a1);
extern char data_ov015_021b5e44[];
extern char data_ov015_021b5e54[];
static inline void setPlanes(int planes) {
 *(volatile unsigned int *)0x04000000 = (*(volatile unsigned int *)0x04000000 & ~0x1f00) | (planes << 8);
}
int func_ov015_021b5818(void) {
 int i;
 char *s=data_ov015_021b5e44;
 int result=0;
 char *p=data_ov015_021b5e54;
 char *dst;
 int count[2]={0,0};
 char *entries;
 char *cells;
 int level;
 int j;
 Display *display=(Display *)0x04000000;
 for(i=0;i<2;p+=0x41c,i++) {
  func_0207ed94((State *)p);
  func_0207ec68((State *)p);
 }
 dst=s+0x448;
 count[1]+=func_ov015_021b405c(s+0x42c,&dst,dst);
 count[1]+=func_ov015_021b2924((Widget *)(s+0x850),s+0x42c,(int)&dst);
 entries=s+0x2c;
 cells=s+0x10;
 for(j=0;j<2;entries+=0x41c,cells+=0x41c,j++) {
  if(count[j]>0) func_0207f05c((State *)cells,entries,(u16)count[j]);
 }
 *(int *)(s+0xc)-=0x1000;
 if(*(int *)(s+0xc)<0) *(int *)(s+0xc)=0;
 level=-16-func_020b3870(-(*(int *)(s+0xc)<<4),*(int *)(s+8));
 func_0208c884((u16 *)0x0400006c,level);
 func_0208c884((u16 *)0x0400106c,level);
 if(*(int *)(s+0xc)==0) {
  setPlanes(0);
  func_0208c884(&display->brightness,-16);
  *(volatile unsigned int *)0x04001000 &= ~0x1f00;
  func_0208c884((u16 *)0x0400106c,-16);
  result=1;
 }
 return result;
}

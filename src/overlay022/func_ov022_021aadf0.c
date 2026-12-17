typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 attr; u16 tile; u16 pad; } Sprite;
typedef struct { int a,b,c,d; } Matrix;
typedef struct {
 char pad0[0xc]; int time;
 struct { char ctx[0x1c]; Sprite sprites[128]; } banks[2];
 char gap848[0x83c];
 void *images[13]; int durations[13]; int positions[13];
 u16 palette[16]; int baseY;
} State;
typedef struct { char pad[0x50]; long a,b; } Control;
typedef struct { int pad; unsigned int mode:3; unsigned int rest:29; } Mode;
typedef struct { char pad[0x54]; u16 keys; } Input;
extern int data_ov022_021abaa0[];
extern State data_ov022_021abae8[];
extern Mode data_02104f4c[];
extern Input data_02104bac;
typedef struct { short slots[13]; short count; } Record;
extern const Record data_ov022_021ab8e4[];
extern const u16 data_ov022_021ab8a8[];
extern void func_ov022_021aa680(int value);
extern int func_ov022_021aa6e0(void *arg0, char **arg1, void *arg2, int x, int y, int arg5);
extern int func_020b3870(int,int);
extern int func_0207ef90(void *, Matrix *);
extern int func_0207f05c(void *, void *, u16);
extern int func_02036590(unsigned int id, int arg);
extern void func_ov022_021ab760(u16 *src,u16 *dst,u32 packed);
extern void func_ov022_021ab804(u16 *src,u16 *dst,u32 packed);
/* The assembly copy routine consumes three argument registers. */
extern void Copy32(const void *,void *,int);

static inline void set_sprite_cursors(char **out, State *state) {
 char *second=(char *)state->banks[1].sprites;
 char *first=(char *)state->banks[0].sprites;
 out[0]=first;
 out[1]=second;
}

static inline void check_finished(const State *state, int *done) {
 if(state->time>=0x17c000 && (data_02104bac.keys&2)) *done=1;
 if(state->time>=0x384000) *done=1;
}

int func_ov022_021aadf0(void) {

 int ticks=data_ov022_021abaa0[21];
 int done=0;
 char *out[2];
 int counts[2]={0,0};

 Matrix matrix;
 u16 colors[16];
 State *state=data_ov022_021abae8;
 int index, delta, spacing, y;
 short id;

 Sprite *sprites;
 int count, affine, j;

 data_ov022_021abaa0[21]=ticks+0x1000;
 if(data_ov022_021abaa0[21] > 0x3c000 && state->time <= 0x78000)
  func_ov022_021aa680(0x100 - ((state->time-0x3c000)*224)/0x3c000);
 id=data_ov022_021ab8e4[data_02104f4c->mode].slots[0];
 y=0x100-state->baseY;
 set_sprite_cursors(out,state);
 y=(y+data_ov022_021ab8a8[id])<<11;

 for(index=0;index<13;index++) {
  delta=state->positions[index]-state->time;
  id=data_ov022_021ab8e4[data_02104f4c->mode].slots[index];
  spacing=id==-1 ? 0x4000 : data_ov022_021ab8a8[id]<<11;
  if(index<12) {
   int next=data_ov022_021ab8e4[data_02104f4c->mode].slots[index+1];
   int n=next==-1?0x4000:data_ov022_021ab8a8[next]<<11;
   spacing+=n;
  }
  /* &state->durations[index] (0x10b8); the member form does not match. */
  int *duration=(int *)((char *)state + (unsigned)index*4 + 0x10b8);
  if(state->durations[(unsigned)index]==0) { y+=spacing; continue; }
  if(delta>=0x1e000) { y+=spacing; continue; }
  if(id!=-1) {
   sprites=(Sprite *)out[0];
   if(delta<0) {matrix.a=0x1000;matrix.b=0;matrix.c=0;matrix.d=0x1000;}
   else {
    matrix.a=func_020b3870(0x1e000000,0x1e000-delta);
    matrix.b=0;matrix.c=0;
    matrix.d=0x1000-func_020b3870(delta<<11,*duration);
    matrix.a=matrix.a < -0x80000 ? -0x80000 : matrix.a;
    matrix.a=matrix.a >= 0x7ffff ? 0x7ffff : matrix.a;
   }
   affine=func_0207ef90(state->banks[0].ctx,&matrix);
   count=func_ov022_021aa6e0(state->banks[0].ctx,out,state->images[index],y>>12,0x60,affine);
   counts[0]+=count;
   for(j=0;j<count;j++) sprites[j].attr=(sprites[j].attr&0xc1fffcff)|0x300|(affine<<25);
   if(delta>=0) {
    u16 *src=state->palette;
    u16 *dst=(u16 *)0x05000200+(index+1)*16;
    for(j=0;j<16;j++) {
     int color=*src++;
     int red=color&31;
     int blue=((color>>10)&31)*(0x1e000-delta)/0x1e000;
     int green=((color>>5)&31)*(0x1e000-delta)/0x1e000;
     red|=(u16)((blue&31)<<10) | ((green&31)<<5);
     *dst++=red;
    }
    for(j=0;j<count;j++) {
     sprites[j].attr &= ~0xc00;
     sprites[j].tile=(sprites[j].tile&~0xf000)|((index+1)<<12);
    }
   }
  }
  y+=spacing;
 }
 if(state->time>=0xb4000) {
  if(state->time<0xc8000) {
   int amount=0xc8000-state->time;
   if(amount>=0xa000) amount=((0x14000-amount)*255)/0xa000;
   else amount=(amount*255)/0xa000;
   func_ov022_021ab760(state->palette,colors,((u32)(u16)(0x100-amount)<<16)|0x10);
   func_ov022_021ab804(colors,(u16 *)0x05000200,((u32)(u16)(amount+0x100)<<16)|0x10);
  } else Copy32(state->palette,(void *)0x05000200,0x20);
 }
 {
  char *s=(char *)state->banks[0].sprites;
  char *c=state->banks[0].ctx;
  for(index=0;index<2;index++) {
   if(counts[index]>0) func_0207f05c(c,s,(u16)counts[index]);
   s+=0x41c;c+=0x41c;
  }
 }
 check_finished(state,&done);
 if(done==1) {
  func_02036590(0x8f00000,20);func_02036590(0x8f00003,20);
  data_ov022_021abaa0[20]=0x14000;data_ov022_021abaa0[21]=0x14000;
 }
 return done;
}

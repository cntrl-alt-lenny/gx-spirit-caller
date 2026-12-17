typedef struct { unsigned low:12, draw:1, time:8, index:2, high:9; } Flags;
typedef struct { char pad[0x2a4]; Flags flags; } Initial;
typedef struct { char pad[0x144]; int x,y,outx,outy; char pad2[0x118]; Flags flags; } State;
typedef struct { short x,y,w,h; } Entry;
typedef struct { Entry header; Entry entries[4]; } Table;
extern Initial data_ov000_021c758c;
extern State data_ov000_021c75c4;
extern Table data_ov000_021b56b4[];
extern short data_020bef80[];
extern void func_ov000_021ad49c(int idx, int a1, int a2, int a3, int a4, int a5);
static inline int fxMul(int a, int b) {
    return (int)(((long long)b*a+0x800)>>12);
}
static inline int lerp(int from, int to, int t) {
    return from+fxMul(to-from,t);
}
void func_ov000_021ae510(unsigned int value) {
 Entry *entries=data_ov000_021b56b4[data_ov000_021c758c.flags.index].entries;
 State *s=&data_ov000_021c75c4;
 if(data_ov000_021c758c.flags.time) {
  if(s->flags.time<16) s->flags.time=0;
  else s->flags.time-=16;
  {
   int t=((255-(int)s->flags.time)<<14)/255;
   long long factor=data_020bef80[(t>>4)*2];
   s->outx=s->x+(int)((((entries[value-1].x<<12)-s->x)*factor+0x800)>>12);
   s->outy=s->y+(int)((factor*(((entries[value-1].y-1)<<12)-s->y)+0x800)>>12);
  }
 }
 func_ov000_021ad49c(s->flags.draw,-1,1,16,(int)&s->outx,1);
}

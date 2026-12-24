typedef struct { int x,y; } Pair;
typedef struct Obj { int f0,f4,kind,fc,f10,f14,state,value; } Obj;
typedef struct State {
 int f0,f4,f8,fc,f10,f14,f18,f1c,f20,f24,f28;
 char pad2c[0x24]; int f50; char pad54[0xc]; int f60;
 char pad64[0x130]; int f194; Obj objects[3];
 char scroll[0x24]; unsigned char f21c; char pad21d[0x17]; int f234;
} State;
typedef struct { char pad[4]; int f4; char pad8[0x2c]; int f34; } ObjA16;
struct F022afb8c_Self;
struct Self0229f160;
typedef struct Self Self;
extern void Touch_GetPoint(int *,int *);
extern unsigned int Touch_IsPressed(void);
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);
extern int Touch_IsPressedTwice(void);
extern int Sound_PlayEffect(int,int,int,int);
extern int func_ov002_021afa10(void);
extern int func_ov002_021afae4(void);
extern int func_ov002_0229f050(struct Self0229f160 *,int,int);
extern void func_ov002_0229f0d0(Obj *);
extern int func_ov002_022a0e7c(Self *,int);
extern void func_ov002_022a0fec(State *,int);
extern int func_ov002_022a15a0(ObjA16 *);
extern Pair func_ov002_022a2930(State *,int);
extern void func_ov002_022ac540(State *);
extern void func_ov002_022ac8b0(State *,int);
extern int func_ov002_022afbb4(struct F022afb8c_Self *);
void func_ov002_022acc10(State *s) {
 int x,y;

 int n,i,index;
 Touch_GetPoint(&x,&y);
 y-=func_ov002_022a15a0((ObjA16 *)s);
 if (func_ov002_022afbb4((struct F022afb8c_Self *)s->scroll)) {
  index=s->f21c ? s->f234 : 0;
  if(s->f28!=index) {s->f28=index; func_ov002_022ac540(s);}
  return;
 }
 n=func_ov002_021afae4()>6 ? 6 : func_ov002_021afae4();
 if(y>=24 && y<40 && x>=36 && x<228) {
  index=(x-36)/24;
  if(Touch_IsPressed()) {
   func_ov002_022ac8b0(s,index);
   s->f60=0;
   Sound_PlayEffect(0x3a,-1,0,1);
   return;
  }
 }
 Pair pos=func_ov002_022a2930(s,0);
 if(y>=pos.y-16 && y<pos.y+16) {
  if(x<pos.x-16) {
   if(s->f28>0) {
    if(--s->f50<=-16) {
     s->f50=-8;
     func_ov002_022a0fec(s,s->f28-1);
     Sound_PlayEffect(0x38,-1,0,3);
     s->f60=0;
    }
   }
   return;
  }
  if(x<func_ov002_022a2930(s,n-1).x+16) {
   if((x-(pos.x-20))%32<8) s->f18=1;
   else {
    index=s->f28+(x-(pos.x-16))/32;
    if(s->f20!=index) {
     func_ov002_022a0fec(s,index);
     Sound_PlayEffect(0x38,-1,0,3);
     s->f60=0;
    } else if(Touch_IsPressedTwice()) {
     n=func_ov002_021afa10();
     if(n>1 || s->f4==-72) {
      if(s->objects[1].f0) func_ov002_0229f0d0(&s->objects[1]);
      else if(s->objects[2].f0) func_ov002_0229f0d0(&s->objects[2]);
     } else if(n) func_ov002_0229f0d0(&s->objects[0]);
    }
    s->f20=index;
   }
   s->f50=0;
   return;
  }
  if(s->f28+6<func_ov002_021afae4()) {
   if(++s->f50>=16) {
    s->f50=8;
    func_ov002_022a0fec(s,s->f28+6);
    Sound_PlayEffect(0x38,-1,0,3);
    s->f60=0;
   }
  }
  return;
 }
 s->f50=0;
 for(i=0;i<s->f194;i++) {
  if(func_ov002_0229f050((struct Self0229f160 *)&s->objects[i],x,y)) {
   s->f14=i; s->f60=1;
   if(func_ov002_022a0e7c((Self *)s,s->f20)) {
    if(Touch_IsHeld()) { s->objects[i].f4=1; return; }
    if(Touch_IsReleased()) func_ov002_0229f0d0(&s->objects[i]);
    return;
   }
  }
 }
}


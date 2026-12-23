typedef unsigned int u32;
typedef struct OvTask_021ac72c { u32 flags, unk04, unk08, unk0c; void (*callback)(struct OvTask_021ac72c *); } OvTask_021ac72c;
typedef struct { char pad[0x130]; OvTask_021ac72c tasks[1]; char pad144[0x1c]; unsigned selection:4; unsigned :28; unsigned active:8; unsigned timer:8; unsigned :16; unsigned :16; unsigned state:8; unsigned :8; unsigned :18; unsigned count:8; unsigned sound:1; unsigned :5; } State;
typedef struct { char pad[0x19c]; unsigned mode:4; unsigned :28; u32 pad1a0; u32 pad1a4; unsigned :18; unsigned count:8; unsigned :6; } Context;
typedef struct { char pad[0x140]; u32 flags; } Global;
typedef struct { char pad[0x3c]; int selection, choice, pad44, resume; } Input;
typedef struct { signed type:8; signed first:8; signed second:8; signed :8; } Entry;
typedef struct { unsigned long long state, multiplier, increment; } Random;
extern State data_ov012_021cc6dc;
extern Context data_ov012_021cc6a0;
extern Global data_ov000_021c73e4;
extern Input data_021040ac;
extern Entry data_ov012_021cc120[];
extern Random data_02102c64;
extern char data_ov012_021cc60c[],data_ov012_021cc628[],data_ov012_021cc640[],data_ov012_021cc658[],data_ov012_021cc674[];
extern char *GetSystemWork(void);
extern void func_02005ca0(int which);
extern void func_02005e20(int which);
extern int func_02018b48(void);
extern char *func_02018b94(void);
extern unsigned int func_02019124(void);
extern void func_0201b7fc(void);
extern int func_0201be64(void);
extern int func_0201be98(void);
extern int func_0201bf4c(void);
extern void func_0201c198(int value);
extern void func_0201c6a0(void);
extern char *func_0202c0c0(int id);
extern int func_02037208(int a0,int r1,int r2,int r3);
extern int OS_SPrintf(signed char *,const signed char *,...);
extern int func_ov000_021ab6cc(void);
extern void func_ov000_021ab6ec(int a,int b);
extern void func_ov000_021ab8f8(void);
extern void func_ov000_021ac578(void *);
extern void func_ov000_021ac72c(OvTask_021ac72c *t);
extern unsigned int func_ov000_021ac760(void *p);
extern int func_ov000_021adb9c(void);
extern int func_ov000_021adbdc(void);
extern void func_ov000_021add44(char *,int);
extern void func_ov000_021ae394(unsigned int index,int a,int b,unsigned int mode);
extern void func_ov000_021ae42c(unsigned int value);
extern int func_ov000_021ae48c(void);
extern unsigned func_ov000_021ae4ac(void);
extern unsigned func_ov000_021ae4c4(void);
extern void func_ov000_021aed18(unsigned int v);
extern void func_ov012_021c9d60(void *o);
extern void func_ov012_021ca18c(void);
extern void func_ov012_021ca450(void);
extern void func_ov012_021cb088(void);
extern void func_ov012_021cb320(void);
extern void func_ov012_021cb400(int,int);
extern void func_ov000_021b12a4(int);
extern int func_ov000_021b142c(void);
extern void func_ov000_021b13b8(void *);
extern int func_ov000_021b1e40(char *);
extern void func_ov000_021b1ab4(void);
int func_ov012_021cb49c(void) {
 State *p=&data_ov012_021cc6dc;
 int done=0;
 int i;
 int index,type,a,b,result;
 Entry *table;
 OvTask_021ac72c *task;
 signed char buffer[0x24];
 data_ov000_021c73e4.flags |= 0x40;
 if(data_ov012_021cc6a0.count) {
  p->count--;
  if(!p->count && p->sound) func_02037208(0xc6,-1,0,1);
 }
 func_ov012_021ca18c();
 switch(p->state) {
 case 0:
  if(!func_ov000_021ab6cc()) break;
  func_ov000_021aed18(1); func_0201b7fc(); func_0201c198(4);
  if(data_021040ac.resume) {
   p->active=1; p->selection=1; p->state=2;
   if(data_ov012_021cc6a0.mode==1) func_02037208(0x53,-1,0,1);
   else func_02037208(0x3a,-1,0,1);
   break;
  }
  if(func_0201be98() || func_0201bf4c()) {
   func_0201c6a0(); func_ov000_021b12a4(*(int *)func_02018b94());
   func_ov000_021aed18(0); p->state=8; break;
  }
  if(data_021040ac.selection) {
   p->selection=data_021040ac.selection; index=p->selection-1;
   if(func_ov000_021b142c()) func_ov000_021add44(func_0202c0c0(p->selection+0x516),0);
   if(data_021040ac.choice) {
    func_ov000_021aed18(0);
    table=data_ov012_021cc120;
    type=table[index].type;
    a=func_ov000_021b1e40(func_0202c0c0(table[index].first+0x51d));
    b=func_ov000_021b1e40(func_0202c0c0(table[index].second+0x521));
    func_ov000_021ae394(type,a,b,1); func_ov012_021cb400(type,index);
    func_ov000_021ae42c(data_021040ac.choice); p->state=9;
   } else p->state++;
  } else {
   if(func_ov000_021b142c()) func_ov000_021add44(func_0202c0c0(0x515),0);
   p->state++;
  }
  break;
 case 9:
  if(func_ov000_021ae4c4()==4) {
   if(!((*(u32 *)(GetSystemWork()+0x900)<<20)>>31)) func_ov000_021ab6ec(0,16);
   p->state=4;
  }
  break;
 case 8:
  if(func_ov000_021b142c()) {
   if(func_02018b48()) { func_ov012_021c9d60(0); p->state=5; }
   else { func_ov000_021adb9c(); func_ov000_021adbdc(); p->state=0; }
  }
  break;
 case 1:
  result=0;
  for(i=0,task=p->tasks;i<1U;i++,task++) {
   func_ov000_021ac578(task);
   if(func_ov000_021ac760(task)) {
    result=1; p->timer=0; p->state=6; func_02037208(0x3a,-1,0,1); break;
   }
  }
  if(!result) { func_ov012_021cb088(); func_ov012_021ca450(); }
  break;
 case 2: {
  int index,type,a,b;
  if(p->active<30) break;
  index=p->selection-1; type=data_ov012_021cc120[index].type;
  if(type==-1) {
   if(p->selection==1 && func_02019124()==255 && !((*(u32 *)(GetSystemWork()+0x900)<<7)>>31)) {
    func_ov000_021aed18(0); func_ov000_021b13b8(data_ov012_021cc60c); p->state=7;
   } else { func_ov012_021c9d60(0); p->state=5; }
  } else {
   func_ov000_021aed18(0);
   if(p->selection==6) {
    if(func_ov000_021b142c()) func_ov000_021add44(func_0202c0c0(0x525),0);
    a=func_ov000_021b1e40(func_0202c0c0(0x526)); b=func_ov000_021b1e40(func_0202c0c0(0x527));
    func_ov000_021ae394(0,a,b,0); p->state++;
   } else {
    a=func_ov000_021b1e40(func_0202c0c0(data_ov012_021cc120[index].first+0x51d)); b=func_ov000_021b1e40(func_0202c0c0(data_ov012_021cc120[index].second+0x521));
    func_ov000_021ae394(type,a,b,1); p->state+=2;
   }
  }
  p->active=0; break;
 }
 case 3:
  if(!func_ov000_021ae48c()) break;
  if(func_ov000_021ae4ac()==1) {
   index=p->selection-1;
   if(func_ov000_021b142c()) func_ov000_021add44(func_0202c0c0(p->selection+0x516),0);
   table=data_ov012_021cc120; type=table[index].type;
   a=func_ov000_021b1e40(func_0202c0c0(table[index].first+0x51d)); b=func_ov000_021b1e40(func_0202c0c0(table[index].second+0x521));
   func_ov000_021ae394(type,a,b,1); func_ov012_021cb400(type,index); p->state++;
  } else {
   func_ov000_021add44(func_0202c0c0(p->selection+0x516),0); func_ov000_021aed18(1); p->state=1;
  }
  break;
 case 4:
  func_ov012_021cb320();
  if(!func_ov000_021ae48c()) break;
  result=func_ov000_021ae4ac(); func_ov000_021aed18(1);
  if(result) {
   func_ov000_021aed18(0);
   if(p->selection==4) {
    switch(result) {
    case 1: func_ov000_021b13b8(data_ov012_021cc628); p->state=7; break;
    case 2:
     if(func_0201be64()) {
      func_0201c198(8);
      if(func_0201be98() || func_0201bf4c()) { func_0201c6a0(); func_ov000_021b12a4(*(int *)func_02018b94()); }
      else func_ov000_021b13b8(data_ov012_021cc640);
     } else {
      if((*(u32 *)(GetSystemWork()+0x900)<<7)>>31) {
       data_02102c64.state=data_02102c64.multiplier*data_02102c64.state+data_02102c64.increment;
       OS_SPrintf(buffer,(const signed char *)data_ov012_021cc658,(unsigned)(((unsigned long long)(unsigned)(data_02102c64.state>>32)*4)>>32)+1);
      } else OS_SPrintf(buffer,(const signed char *)data_ov012_021cc674);
      func_ov000_021b13b8(buffer);
     }
     p->state=7; break;
    }
   } else { func_ov012_021c9d60(0); p->state++; }
  } else { func_ov000_021aed18(1); p->state=1; }
  break;
 case 5:
  if(func_ov000_021ab6cc()) done=1;
  break;
 case 7:
  if(!func_ov000_021b142c()) break;
  func_ov000_021aed18(1);
  if(func_02018b48()) { func_ov012_021c9d60(0); p->state=5; break; }
  func_0201c198(4);
  if(func_0201be98() || func_0201bf4c()) {
   func_0201c6a0(); func_ov000_021b12a4(*(int *)func_02018b94()); func_ov000_021aed18(0); break;
  }
  if(func_ov000_021b142c()) func_ov000_021add44(func_0202c0c0(p->selection+0x516),0);
  func_ov000_021adb9c(); p->state=1; break;
 case 6:
  p->timer++;
  if(p->timer>=30) { func_ov012_021c9d60(0); p->state=5; }
  break;
 }
 i=0; task=p->tasks; while(i<1U) { func_ov000_021ac72c(task); i++; task++; }
 func_ov000_021b1ab4(); func_02005e20(1); func_02005e20(2); func_02005ca0(1); func_02005ca0(2); func_ov000_021ab8f8();
 return done;
}








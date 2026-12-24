#include <runtime/string.h>

typedef unsigned int u32;
typedef struct { char pad[0xbe4]; char suffix[3]; } Tail;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u32 n0,n1,n2; u16 a0[0x50],a1[0xf],a2[0x1f]; } Out;
typedef struct {
 char p0[0x38]; u32 f38; char p3c[0xb4c];
 int b88,b8c; u32 b90; int b94,b98,b9c,ba0,ba4; char pba8[0xc];
 int bb4,bb8,bbc[2],bc4[2]; u8 bcc[2]; char pbce[0x34]; u8 c02[2];
 char pc04[0x34]; u32 c38; int c3c,c40,c44,c48; char pc4c[0x210]; int e5c;
} State;
typedef struct { unsigned a:10,b:10,c:8,d:4; } Counts;
typedef struct { char p0[4]; unsigned lang:3; unsigned unused:29; char p8[0xa34]; u8 a3c:3; char pa3d[0x3f]; Counts a7c; } Save;
extern State data_02103fcc;
extern Save data_02104e6c;
extern Counts data_021058e8;
extern Out data_02104c18[];
extern char data_02104bd0[][0x1a], data_02104b9a[][0x1a];
extern int data_02104c0c[],data_02104b88[];
extern u8 data_0210596c[];
extern u16 data_0210586c[];
extern char data_021058a9[],Ov010_RunPuzzleScene[],func_ov006_021b2d58[];
extern int func_ov004_021cb438(void),func_ov004_021d6de4(void),Ov003_RunJankenScene(void),func_ov002_0229ac78(void);
extern int func_02034734(void),func_02034768(void),func_020117a8(void),func_02000ef8(void);
extern void func_02007188(int,int,int);
extern void func_02012420(int,u8 *);
extern int func_020119a8(int);
extern char *func_020119e0(int i);
extern u32 func_02011a48(int);
extern int func_02011b68(Out *,int);
extern void func_02011c38(Out *,u32);
extern int func_0202ada4(int);
extern void func_0202adc8(int),func_0202aeec(void);
extern char *func_0202c06c(int id);
extern int func_020aace8(const char *);
extern void func_02019504(int,int,int),func_02019560(u32),func_0201ac44(int);
int func_020125e8(void) {
 Out *out; char *buffer; u8 *bytes; char *other; Tail *tail; int i; int id; int seed; int temp[15];
 if (func_02034734()!=0 && func_02034768()==0) {
  data_02103fcc.ba0=0;
  if (func_02034734()==1) func_02007188(4,1,(int)func_ov004_021cb438);
  else func_02007188(4,1,(int)func_ov004_021d6de4);
  return 0;
 }
 switch (data_02103fcc.ba0) {
 case 0:
  if (func_02034734()==0 && data_02103fcc.b88!=3) {
   func_0202ada4((int)temp); func_0202adc8(0);
   out=data_02104c18; buffer=data_02104bd0[0]; bytes=(u8 *)&data_02103fcc; other=data_02104b9a[0]; 
   for (i=0,seed=0,tail=(Tail *)&data_02103fcc;i<2;i++) {
    char *name;
    if (data_02103fcc.bc4[i]>=0) {
     id=data_02103fcc.bc4[i];
     if (!id) { func_02012420(i,data_0210596c); data_02103fcc.ba4=data_0210586c[0x29]; }
     else if (id<func_020117a8()) {
      func_02011b68(out,func_020119a8(id));
      strcpy(buffer,func_020119e0(id));
      bytes[0xc02]=data_02104e6c.lang;
      data_02103fcc.ba4=func_02011a48(id);
     } else {
      func_02011c38(out,data_02103fcc.c38+seed);
      strcpy(buffer,func_0202c06c(0x8cb));
      bytes[0xc02]=data_02104e6c.lang;
      data_02103fcc.ba4=data_0210586c[0x29];
     }
    }
    if (data_02103fcc.bbc[i]==0) {
     strcpy(other,data_021058a9);
     bytes[0xbcc]=data_02104e6c.a3c;
    } else {
     if (data_02103fcc.bbc[i]==0) name=data_021058a9;
     else name=func_0202c06c(data_02103fcc.bbc[i]+0x578);
     if ((u32)func_020aace8(name)>0x18) {
      strncpy(other,name,0x18);
      tail->suffix[0]='.';
      tail->suffix[1]='.';
      tail->suffix[2]=0;
     } else strcpy(other,name);
     bytes[0xbcc]=data_02104e6c.lang;
    }
    out++; buffer+=0x1a; bytes++; seed+=1000; other+=0x1a; tail=(Tail *)((char *)tail+0x1a);
   }
   if (data_02103fcc.c38==0) data_02103fcc.c38=(u16)data_02103fcc.f38;
   func_0202aeec();
  }
  data_02103fcc.b90=0; data_02103fcc.b98=0; data_02103fcc.b94=0; data_02103fcc.b9c=0; data_02103fcc.bb8=0;
  data_02103fcc.ba0++;
 case 1:
  data_02103fcc.ba0++;
  if (data_02103fcc.c48>=2) { func_02007188(3,1,(int)Ov003_RunJankenScene); return 0; }
 case 2:
  func_02007188(2,-1,(int)func_ov002_0229ac78); data_02103fcc.ba0++; return 0;
 case 3:
  if (data_02103fcc.b88!=3 && data_02104c0c[data_02103fcc.c3c]!=1) {
   if (func_02034734()==0) {
    if (data_02104b88[1-data_02103fcc.c3c]!=0) func_02019504(data_02104b88[1-data_02103fcc.c3c],data_02103fcc.e5c-1,1);
   } else {
    int n;
    n=data_02104e6c.a7c.a<0x3ff?1:0;
    data_021058e8.a+=n;
    switch(data_02103fcc.e5c) {
    case 1: n=data_02104e6c.a7c.b<0x3ff?1:0; data_021058e8.b+=n; break;
    case 2: n=data_02104e6c.a7c.c<0xff?1:0; data_021058e8.c+=n; break;
    case 3: n=data_02104e6c.a7c.d<0xf?1:0; data_021058e8.d+=n; break;
    }
   }
   data_02103fcc.c38=(u16)data_02103fcc.f38;
  }
  if (data_02103fcc.b9c!=0) {
   data_02103fcc.ba0=0;
   if (func_02034734()!=0) {
    if (func_02034734()==1) func_02007188(4,1,(int)func_ov004_021cb438);
    else func_02007188(4,1,(int)func_ov004_021d6de4);
    return 0;
   }
   if (data_02103fcc.b88==3) { func_02007188(5,10,(int)Ov010_RunPuzzleScene); return 0; }
   if (data_02104b88[1-data_02103fcc.c3c]!=0) func_0201ac44(data_02104b88[1-data_02103fcc.c3c]);
   func_02019560(data_02103fcc.b9c-1);
   if (func_02000ef8()!=0) return 0; else return 1;
  }
  data_02103fcc.b90++;
  if (data_02103fcc.b90>=3 || data_02103fcc.bb4==0) data_02103fcc.b88=2;
  data_02103fcc.ba0++; return 0;
 case 4:
  func_02007188(5,6,(int)func_ov006_021b2d58); data_02103fcc.ba0++; return 0;
 case 5:
  data_02103fcc.ba0=1;
  if (func_02034734()!=0) {
   if (func_02034734()==1) func_02007188(4,1,(int)func_ov004_021cb438);
   else func_02007188(4,1,(int)func_ov004_021d6de4);
  }
  return 0;
 }
 return 1;
}

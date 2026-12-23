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
extern State data_021040ac;
extern Save data_02104f4c;
extern Counts data_021059c8;
extern Out data_02104cf8[];
extern char data_02104cb0[][0x1a], data_02104c7a[][0x1a];
extern int data_02104cec[],data_02104c68[];
extern u8 data_02105a4c[];
extern u16 data_0210594c[];
extern char data_02105989[],func_ov010_021b4028[],func_ov006_021b2e58[];
extern int func_ov004_021cb518(void),func_ov004_021d6ed0(void),func_ov003_021ca1fc(void),func_ov002_0229ad88(void);
extern int func_02034784(void),func_020347b8(void),func_020117dc(void),func_02000ef8(void);
extern void func_020071a4(int,int,int);
extern void func_02012454(int,u8 *);
extern int func_020119dc(int);
extern char *func_02011a14(int i);
extern u32 func_02011a7c(int);
extern int func_02011b9c(Out *,int);
extern void func_02011c6c(Out *,u32);
extern int func_0202adf8(int);
extern void func_0202ae1c(int),func_0202af40(void);
extern char *func_0202c0c0(int id);
extern char *func_020aadf8(char *,const char *);
extern char *func_020aaec0(char *,const char *,u32);
extern int func_020aaddc(const char *);
extern void func_02019538(int,int,int),func_02019594(u32),func_0201ac84(int);
int func_0201261c(void) {
 Out *out; char *buffer; u8 *bytes; char *other; Tail *tail; int i; int id; int seed; int temp[15];
 if (func_02034784()!=0 && func_020347b8()==0) {
  data_021040ac.ba0=0;
  if (func_02034784()==1) func_020071a4(4,1,(int)func_ov004_021cb518);
  else func_020071a4(4,1,(int)func_ov004_021d6ed0);
  return 0;
 }
 switch (data_021040ac.ba0) {
 case 0:
  if (func_02034784()==0 && data_021040ac.b88!=3) {
   func_0202adf8((int)temp); func_0202ae1c(0);
   out=data_02104cf8; buffer=data_02104cb0[0]; bytes=(u8 *)&data_021040ac; other=data_02104c7a[0]; 
   for (i=0,seed=0,tail=(Tail *)&data_021040ac;i<2;i++) {
    char *name;
    if (data_021040ac.bc4[i]>=0) {
     id=data_021040ac.bc4[i];
     if (!id) { func_02012454(i,data_02105a4c); data_021040ac.ba4=data_0210594c[0x29]; }
     else if (id<func_020117dc()) {
      func_02011b9c(out,func_020119dc(id));
      func_020aadf8(buffer,func_02011a14(id));
      bytes[0xc02]=data_02104f4c.lang;
      data_021040ac.ba4=func_02011a7c(id);
     } else {
      func_02011c6c(out,data_021040ac.c38+seed);
      func_020aadf8(buffer,func_0202c0c0(0x8cb));
      bytes[0xc02]=data_02104f4c.lang;
      data_021040ac.ba4=data_0210594c[0x29];
     }
    }
    if (data_021040ac.bbc[i]==0) {
     func_020aadf8(other,data_02105989);
     bytes[0xbcc]=data_02104f4c.a3c;
    } else {
     if (data_021040ac.bbc[i]==0) name=data_02105989;
     else name=func_0202c0c0(data_021040ac.bbc[i]+0x578);
     if ((u32)func_020aaddc(name)>0x18) {
      func_020aaec0(other,name,0x18);
      tail->suffix[0]='.';
      tail->suffix[1]='.';
      tail->suffix[2]=0;
     } else func_020aadf8(other,name);
     bytes[0xbcc]=data_02104f4c.lang;
    }
    out++; buffer+=0x1a; bytes++; seed+=1000; other+=0x1a; tail=(Tail *)((char *)tail+0x1a);
   }
   if (data_021040ac.c38==0) data_021040ac.c38=(u16)data_021040ac.f38;
   func_0202af40();
  }
  data_021040ac.b90=0; data_021040ac.b98=0; data_021040ac.b94=0; data_021040ac.b9c=0; data_021040ac.bb8=0;
  data_021040ac.ba0++;
 case 1:
  data_021040ac.ba0++;
  if (data_021040ac.c48>=2) { func_020071a4(3,1,(int)func_ov003_021ca1fc); return 0; }
 case 2:
  func_020071a4(2,-1,(int)func_ov002_0229ad88); data_021040ac.ba0++; return 0;
 case 3:
  if (data_021040ac.b88!=3 && data_02104cec[data_021040ac.c3c]!=1) {
   if (func_02034784()==0) {
    if (data_02104c68[1-data_021040ac.c3c]!=0) func_02019538(data_02104c68[1-data_021040ac.c3c],data_021040ac.e5c-1,1);
   } else {
    int n;
    n=data_02104f4c.a7c.a<0x3ff?1:0;
    data_021059c8.a+=n;
    switch(data_021040ac.e5c) {
    case 1: n=data_02104f4c.a7c.b<0x3ff?1:0; data_021059c8.b+=n; break;
    case 2: n=data_02104f4c.a7c.c<0xff?1:0; data_021059c8.c+=n; break;
    case 3: n=data_02104f4c.a7c.d<0xf?1:0; data_021059c8.d+=n; break;
    }
   }
   data_021040ac.c38=(u16)data_021040ac.f38;
  }
  if (data_021040ac.b9c!=0) {
   data_021040ac.ba0=0;
   if (func_02034784()!=0) {
    if (func_02034784()==1) func_020071a4(4,1,(int)func_ov004_021cb518);
    else func_020071a4(4,1,(int)func_ov004_021d6ed0);
    return 0;
   }
   if (data_021040ac.b88==3) { func_020071a4(5,10,(int)func_ov010_021b4028); return 0; }
   if (data_02104c68[1-data_021040ac.c3c]!=0) func_0201ac84(data_02104c68[1-data_021040ac.c3c]);
   func_02019594(data_021040ac.b9c-1);
   if (func_02000ef8()!=0) return 0; else return 1;
  }
  data_021040ac.b90++;
  if (data_021040ac.b90>=3 || data_021040ac.bb4==0) data_021040ac.b88=2;
  data_021040ac.ba0++; return 0;
 case 4:
  func_020071a4(5,6,(int)func_ov006_021b2e58); data_021040ac.ba0++; return 0;
 case 5:
  data_021040ac.ba0=1;
  if (func_02034784()!=0) {
   if (func_02034784()==1) func_020071a4(4,1,(int)func_ov004_021cb518);
   else func_020071a4(4,1,(int)func_ov004_021d6ed0);
  }
  return 0;
 }
 return 1;
}

typedef struct {
 int f0, f4, f8, fc, f10, f14, f18, f1c;
 unsigned flag:1;
 unsigned :31;
} Slot;
typedef struct {
 int field_00;
 char pad04[0x3c];
 int field_40, field_44, field_48, field_4c, field_50, field_54, field_58, field_5c;
 char pad60[0x14]; int field_74;
} obj_021bbdc0_t;
extern int func_020371b8(int a0, int r1, int r2, int r3);
extern unsigned short func_ov006_021b6c1c(char *p,int sel,int idx,int flag);
extern int func_ov006_021bbcb4(obj_021bbdc0_t *p);
extern int func_ov006_021be3c4(int *obj);
extern int func_ov006_021be44c(char *out);
extern int func_ov006_021be48c(void *obj);
extern int func_ov006_021bdbd0(char *self);
extern int func_ov006_021bf348(int *obj);
extern int func_ov006_021c1558(void *obj,int value);
extern int func_ov006_021c156c(void *p);
extern int func_ov006_021c6ab4(void *obj,int value);
extern int func_ov006_021c6ac8(void *p);
extern int func_ov006_021c6adc(void *x);
extern int func_ov006_021bd7a0(void *self);
extern void func_ov006_021bc350(void *self,int a,int b,int c,int d);
extern void func_ov006_021c0b08(void *self);
extern void func_ov006_021be4ac(void *self);
extern void func_ov006_021be5e8(void *self);
extern void func_ov006_021bbfc0(void *self);
extern void func_ov006_021bf738(void *self);
extern char data_ov006_0224f328[],data_ov006_0225dd50[],data_ov006_0225ca3c[];
extern int data_02103fcc[];
#define F(off) (*(int *)(self + (off)))
int func_ov006_021bb848(char *self) {
 char *base = data_ov006_0224f328;
 Slot *slot = (Slot *)(self + 0xa0) + F(0x50);
 int refresh = 0;
 int result = 0;
 switch(F(0x54)) {
 case 0:
  switch(F(0x40)) {
  case 0: case 3:
   if(F(0x50)==4) {
    func_020371b8(0x91,-1,0,1);
    F(0x50)=F(0x5c);
    refresh=1;
    func_ov006_021bbcb4((obj_021bbdc0_t *)self);
    func_ov006_021c0b08(self);
    func_ov006_021bc350(self,0,1,0,0);
   } else {
    if(func_ov006_021be3c4((int *)self)) func_020371b8(0x46,-1,0,1);
    else func_020371b8(0x43,-1,0,1);
   }
   break;
  case 1:
   if(func_ov006_021be44c(self)) func_020371b8(0x46,-1,0,1);
   else func_020371b8(0x43,-1,0,1);
   break;
  case 2:
   func_ov006_021be48c(self);
   func_020371b8(0x46,-1,0,1);
   break;
  default:
   func_020371b8(0x42,-1,0,1);
   F(0x44)=0;
   result=1;
   break;
  }
  break;
 case 1:
  func_020371b8(0x3a,-1,0,1);
  result=1; F(0x44)=1;
  break;
 case 2:
  func_020371b8(0x46,-1,0,1);
  func_ov006_021bdbd0(self);
  refresh=1;
  break;
 case 5:
  func_020371b8(0x35,-1,0,1);
  func_ov006_021c6adc(data_ov006_0225dd50);
  break;
 case 30:
  func_020371b8(0x46,-1,0,1);
  func_ov006_021c6ab4(data_ov006_0225dd50, !func_ov006_021c6ac8(data_ov006_0225dd50));
  break;
 case 31:
  func_020371b8(0x46,-1,0,1);
  func_ov006_021c1558(data_ov006_0225ca3c, !func_ov006_021c156c(data_ov006_0225ca3c));
  break;
 default:
  if(F(0x54)==3 || F(0x54)==4 || (F(0x54)>=7 && F(0x54)<=13)) {
   if(func_ov006_021bd7a0(self)) func_020371b8(0x46,-1,0,1);
  } else if(F(0x54)==6) {
   if(F(0x78)) {
    func_020371b8(0x3a,-1,0,1);
    F(0x88)=5; F(0x8c)=-1; F(0x90)=-1;
   } else func_020371b8(0x43,-1,0,1);
  } else if(F(0x54)>=22 && F(0x54)<=25) {
   int v;
   func_020371b8(0x46,-1,0,1);
   v=func_ov006_021b6c1c(base,F(0x50),slot->f8+(F(0x54)-22),slot->flag);
   F(0x88)=2; F(0x8c)=v;
  } else if(F(0x54)>=26 && F(0x54)<=29) {
   int v;
   func_020371b8(0x46,-1,0,1);
   v=func_ov006_021b6c1c(base,F(0x50),slot->f8+(F(0x54)-26),slot->flag);
   F(0x88)=3; F(0x8c)=v;
  } else if(F(0x54)>=14 && F(0x54)<=17) {
   int old=F(0x50);
   F(0x50)=F(0x54)-14;
   if(F(0x50)!=old) {
    func_020371b8(0x56,-1,0,1);
    refresh=1;
    func_ov006_021bbcb4((obj_021bbdc0_t *)self);
    func_ov006_021c0b08(self);
    if(F(0x40)==5) func_ov006_021bf348((int *)self);
    func_ov006_021bc350(self,0,1,0,0);
   }
  }
  break;
 }
 if(refresh) {
  func_ov006_021be4ac(self);
  func_ov006_021be5e8(self);
  func_ov006_021bbfc0(self);
  func_ov006_021bf738(self);
  data_02103fcc[7]=1;
 }
 return result;
}


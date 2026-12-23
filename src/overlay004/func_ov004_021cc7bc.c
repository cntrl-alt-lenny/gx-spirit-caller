extern char data_ov004_0220b500[];
typedef struct { char pad[0x60]; short value; } Half; extern Half data_02104dac;
typedef struct { char pad[0xbcc]; signed char a; unsigned char b; char pad2[0x186]; int count; } Global; extern Global data_021040ac;
extern char data_02104c7a[];
extern char data_02104c94[];
extern char data_02105989[];
extern char data_ov004_022915e8[];
typedef struct { char pad[0xa3c]; unsigned char value:3; unsigned char other:5; } Flags;
extern Flags data_02104f4c;
extern int func_ov004_021cc74c(int, void *);
extern unsigned char func_0202b9ec(int);
extern int func_02037208(int,int,int,int);
extern char *func_020aadf8(char *, const char *);
extern void func_0201d114(int);
extern char *func_0202c0c0(int id);
extern int func_ov004_021d8798(void *,char *,int);
#define F(o) (*(int *)(b+(o)))
typedef union { int type; struct { int type; signed char a; char pad; char name[26]; } first; struct { int type; char pad[4]; signed char a; char name[23]; } second; } Record;
typedef struct { int type; signed char a; char pad; char name[26]; } First;
void func_ov004_021cc7bc(int n) {
 Record rec;
 char *b=data_ov004_0220b500;
 func_ov004_021cc74c(n,&rec);
 if((unsigned int)rec.type>=4000) {
  if((int)func_0202b9ec(rec.type)<3) {
   data_02104dac.value=(short)rec.type;
   data_021040ac.count=3-func_0202b9ec(rec.type);
   F(0x48)=4;
   F(0x54)=23;
  } else {
   func_02037208(67,-1,0,1);
   return;
  }
 } else {
  if(*(int *)(b+0x20c+n*4)!=0) {
   First *p = (First *)&rec;
   data_021040ac.a=p->a;
   data_021040ac.b=data_02104f4c.value;
   func_020aadf8(data_02104c7a,p->name);
   func_020aadf8(data_02104c94,data_02105989);
   F(0x44)=1;
   func_0201d114(n);
  } else {
   data_021040ac.a=rec.second.a;
   data_021040ac.b=data_02104f4c.value;
   func_020aadf8(data_02104c7a,rec.second.name);
   func_020aadf8(data_02104c94,data_02105989);
   F(0x44)=0;
   func_0201d114(n);
  }
  F(0x88)=n;
  *(int *)(b+0xb8+(n%5)*32)=3;
  F(0x74)=0;
  F(0x7c)=0;
  F(0x78)=0;
  F(0x54)=2;
  func_ov004_021d8798(data_ov004_022915e8,func_0202c0c0(213),0);
 }
 func_02037208(58,-1,0,1);
}

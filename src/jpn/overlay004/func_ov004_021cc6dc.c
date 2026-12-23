extern char data_ov004_0220b2a0[];
typedef struct { char pad[0x60]; short value; } Half; extern Half data_02104ccc;
typedef struct { char pad[0xbcc]; signed char a; unsigned char b; char pad2[0x186]; int count; } Global; extern Global data_02103fcc;
extern char data_02104b9a[];
extern char data_02104bb4[];
extern char data_021058a9[];
extern char data_ov004_02291388[];
typedef struct { char pad[0xa3c]; unsigned char value:3; unsigned char other:5; } Flags;
extern Flags data_02104e6c;
extern int func_ov004_021cc66c(int, void *);
extern unsigned char func_0202b998(int);
extern int func_020371b8(int,int,int,int);
extern char *func_020aad04(char *, const char *);
extern void func_0201d0c0(int);
extern char *func_0202c06c(int id);
extern int func_ov004_021d86ac(void *,char *,int);
#define F(o) (*(int *)(b+(o)))
typedef union { int type; struct { int type; signed char a; char pad; char name[26]; } first; struct { int type; char pad[4]; signed char a; char name[23]; } second; } Record;
typedef struct { int type; signed char a; char pad; char name[26]; } First;
void func_ov004_021cc6dc(int n) {
 Record rec;
 char *b=data_ov004_0220b2a0;
 func_ov004_021cc66c(n,&rec);
 if((unsigned int)rec.type>=4000) {
  if((int)func_0202b998(rec.type)<3) {
   data_02104ccc.value=(short)rec.type;
   data_02103fcc.count=3-func_0202b998(rec.type);
   F(0x48)=4;
   F(0x54)=23;
  } else {
   func_020371b8(67,-1,0,1);
   return;
  }
 } else {
  if(*(int *)(b+0x20c+n*4)!=0) {
   First *p = (First *)&rec;
   data_02103fcc.a=p->a;
   data_02103fcc.b=data_02104e6c.value;
   func_020aad04(data_02104b9a,p->name);
   func_020aad04(data_02104bb4,data_021058a9);
   F(0x44)=1;
   func_0201d0c0(n);
  } else {
   data_02103fcc.a=rec.second.a;
   data_02103fcc.b=data_02104e6c.value;
   func_020aad04(data_02104b9a,rec.second.name);
   func_020aad04(data_02104bb4,data_021058a9);
   F(0x44)=0;
   func_0201d0c0(n);
  }
  F(0x88)=n;
  *(int *)(b+0xb8+(n%5)*32)=3;
  F(0x74)=0;
  F(0x7c)=0;
  F(0x78)=0;
  F(0x54)=2;
  func_ov004_021d86ac(data_ov004_02291388,func_0202c06c(213),0);
 }
 func_020371b8(58,-1,0,1);
}

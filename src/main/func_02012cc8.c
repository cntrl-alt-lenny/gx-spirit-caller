#include <nitro/types.h>
typedef struct {
 char p0[0x38]; u32 f38; char p3c[0xb30];
 int state; u32 row; int drawn; u32 digit; char p7c[8];
 u32 b84,b88,b8c; char p90[0x10]; int ba0; char pa4[0xc];
 int bb0,bb4; char pb8[4]; int bbc[2]; int bc4[2];
 char pcc[0x6c]; u32 c38; int c3c,c40,c44,c48;
 char pc4c[0x218]; unsigned flag0:1; unsigned flag1:1; unsigned :30;
} State;
typedef struct { unsigned a,b; unsigned char pad8[0x14]; unsigned low8:8; unsigned :24; unsigned char pad20[4]; unsigned :17; unsigned mid4:4; unsigned :11; } state_t;
extern State data_021040ac;
typedef struct { char pad[0x54]; unsigned short pressed; unsigned short repeat; } Pad;
extern char data_02104bac[];
extern int data_02104c70[];
extern struct { int x; unsigned bits:3; unsigned :29; } data_02104f4c;
extern state_t data_02102c90;
extern char data_0218fe80[],data_02105989[];
extern int data_020c4ee8[],data_020c4fe8[];
extern s8 data_020c58c4[],data_020c58b0[],data_020c58cc[],data_020c58dc[],data_020c58f0[],data_020c5904[],data_020c5918[],data_020c592c[],data_020c5934[],data_020c5954[],data_020c5944[],data_020c594c[],data_020c5960[],data_020c596c[],data_020c5974[],data_020c597c[],data_020c5994[],data_020c598c[],data_020c5990[],data_020c59ac[],data_020c59c0[];
extern void func_020018d4(int);
extern int func_0202adf8(int);
extern void func_0202c070(int);
extern int func_020117dc(void),func_020119f4(int),func_02011b84(void),func_02011b8c(int);
extern void func_02001d0c(state_t*,int,int),func_02001d68(int);
extern int func_0208df0c(void);
extern void func_02094504(int,int,int);
extern s32 OS_SPrintf(s8*,const s8*,...);
extern char *func_0202c0c0(int id);
extern char *func_02011a14(int i);
/* The first two arguments are the context and text pointers; the definition of 4f88 spells both as int. */
extern void func_02004f58(void *,s8 *,int,int,int,int);
extern void func_02004f88(void *,s8 *,int,int,int,int);
extern void func_020125ac(int unused0);
extern void func_02012560(int,int),func_0202c1ac(void),func_0202af40(void),func_02001ba4(void),func_020057dc(void*);
extern int func_0201261c(void);
#define S data_021040ac
#define PAD (*(Pad *)data_02104bac)
#define K PAD.repeat
int func_02012cc8(void) {
 int i,n;
 int digits[5];
 s8 buf[256];
 switch(S.state) {
 case 0:
 S.c3c=0; S.c48=0; S.c38=(unsigned short)S.f38; S.bc4[0]=0; S.bc4[1]=1; S.bb0=0; S.bb4=-1; S.c40=0; S.flag0=1;
 S.state++; S.row=0; S.drawn=0; S.digit=0;
 func_020018d4(2); func_0202adf8((int)data_0218fe80); func_0202c070(0); break;
 case 1:
 if (!S.drawn || K) {
 S.drawn=1;
 { int u=(K&0x80) && S.row<10; int d=(K&0x40) && S.row>0; int v=S.row-d; S.row=v+u; }
 switch(S.row) {
 case 0: case 1: { int u=(K&0x10)&&data_02104c70[S.row]<func_020117dc()-1; int d=(K&0x20)&&data_02104c70[S.row]>0; int v=data_02104c70[S.row]-d; data_02104c70[S.row]=v+u; break; }
 case 2: { int u=(K&0x10)&&S.c40<2; int d=(K&0x20)&&S.c40>0; int v=S.c40-d; S.c40=v+u; break; }
 case 3: { int u=(K&0x10)&&S.c48<2; int d=(K&0x20)&&S.c48>0; int v=S.c48-d; S.c48=v+u; break; }
 case 4: { int u=(K&0x10)&&S.bb0<1; int d=(K&0x20)&&S.bb0>0; int v=S.bb0-d; S.bb0=v+u; break; }
 case 5: {
 { int u=(K&0x200)&&S.digit<4; int d=(K&0x100)&&S.digit>0; int v=S.digit-d; S.digit=v+u; }
 n=S.c38;
 for(i=0;i<5;i++) { digits[i]=n%10; n/=10; }
 { int u=(K&0x10)&&digits[S.digit]<9; int d=(K&0x20)&&digits[S.digit]>0; int v=digits[S.digit]-d; digits[S.digit]=v+u; }
 S.c38=0;
 for(i=4;i>=0;i--) S.c38=S.c38*10+digits[i];
 S.c38 = S.c38<0xffff ? S.c38 : 0xffff;
 break; }
 case 6: { int u=(K&0x10)&&S.b88<3; int d=(K&0x20)&&S.b88>0; int v=S.b88-d; S.b88=v+u; break; }
 case 7: { int u=(K&0x10)&&S.b84<64; int d=(K&0x20)&&S.b84>0; int v=S.b84-d; S.b84=v+u; break; }
 case 8: { int u=(K&0x10)&&S.b8c<func_02011b84()-1; int d=(K&0x20)&&S.b8c>0; int v=S.b8c-d; S.b8c=v+u; break; }
 case 9: { int u=(K&0x10)&&S.flag0<1; int d=(K&0x20)&&S.flag0>0; int v=S.flag0-d; S.flag0=v+u; break; }
 case 10: { int u=(K&0x10)&&S.flag1<1; int d=(K&0x20)&&S.flag1>0; int v=S.flag1-d; S.flag1=v+u; break; }
 }
 { State *menu; int j, line=0; int n;
 func_02001d0c(&data_02102c90,32,24);
 func_02094504(0,func_0208df0c(),0x8000); func_02001d68(0);
 menu=&S;
 for(j=0;j<2;j++) {
 char *name;
 n=menu->bc4[j];
 if(n==0) { menu->bbc[j]=0; OS_SPrintf(buf,data_020c58b0,j,n,data_020c58c4,data_020c58cc); }
 else if(n<func_020117dc()) {
 menu->bbc[j]=func_020119f4(n);
 func_02001d68(data_02104f4c.bits);
 if(menu->bbc[j]==0) name=data_02105989; else name=func_0202c0c0(menu->bbc[j]+0x578);
 OS_SPrintf(buf,data_020c58dc,j,n,name,func_02011a14(n));
 }
 func_02004f58(&data_02102c90,buf,func_0208df0c(),16,(line+1)*10,10);
 line++;
 }
 func_02001d68(0);
 switch(S.c40) {
 case 0: OS_SPrintf(buf,data_020c58f0); break;
 case 1: OS_SPrintf(buf,data_020c5904); break;
 case 2: OS_SPrintf(buf,data_020c5918); break;
 }
 func_02004f88(&data_02102c90,buf,func_0208df0c(),16,(line+1)*10,10);
 if(S.c48<2) OS_SPrintf(buf,data_020c592c,S.c48); else OS_SPrintf(buf,data_020c5934);
 func_02004f88(&data_02102c90,buf,func_0208df0c(),16,(line+2)*10,10);
 OS_SPrintf(buf,data_020c5954,S.bb0?data_020c5944:data_020c594c);
 func_02004f88(&data_02102c90,buf,func_0208df0c(),16,(line+3)*10,10);
 OS_SPrintf(buf,data_020c5960,S.c38);
 func_02004f88(&data_02102c90,buf,func_0208df0c(),16,(line+4)*10,10);
 OS_SPrintf(buf,data_020c596c,data_020c4ee8[S.b88]);
 func_02004f88(&data_02102c90,buf,func_0208df0c(),16,(line+5)*10,10);
 OS_SPrintf(buf,data_020c5974,data_020c4fe8[S.b84]);
 func_02004f88(&data_02102c90,buf,func_0208df0c(),16,(line+6)*10,10);
 OS_SPrintf(buf,data_020c597c,func_02011b8c(S.b8c));
 func_02004f88(&data_02102c90,buf,func_0208df0c(),16,(line+7)*10,10);
 OS_SPrintf(buf,data_020c5994,S.flag0?data_020c598c:data_020c5990);
 func_02004f88(&data_02102c90,buf,func_0208df0c(),16,(line+8)*10,10);
 OS_SPrintf(buf,data_020c59ac,S.flag1?data_020c598c:data_020c5990);
 func_02004f88(&data_02102c90,buf,func_0208df0c(),16,(line+9)*10,10);
 func_02004f88(&data_02102c90,data_020c59c0,func_0208df0c(),0,(S.row+1)*10,10);
 }
 }
 if(PAD.pressed&0xc00) { func_020125ac(0); S.state++; }
 else if(PAD.pressed&3) {
 if(S.b88==3) func_02012560(S.b8c,0);
 else switch(S.c40) {
 case 0: S.c3c=0; S.c40=0; S.c44=1; break;
 case 1: S.c3c=0; S.c40=1; S.c44=1; break;
 case 2: S.c3c=1; S.c44=0; S.c40=1; break;
 }
 S.bb4 = (S.bb0 && S.b88==1) ? 0x23280 : -1;
 S.state++;
 }
 break;
 case 2:
 func_0202c1ac(); func_0202af40(); func_02001ba4(); S.ba0=0; func_020057dc(func_0201261c); return 0;
 }
 return 0;
}

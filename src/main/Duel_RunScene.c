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
extern State gSharedState;
extern Save gSave;
extern Counts data_021059c8;
extern Out data_02104cf8[];
extern char data_02104cb0[][0x1a], data_02104c7a[][0x1a];
extern int data_02104cec[],data_02104c68[];
extern u8 data_02105a4c[];
extern u16 data_0210594c[];
extern char data_02105989[];
extern int Ov010_RunPuzzleScene(void), Ov006_RunSideExchangeScene(void);
extern int Ov004_RunWirelessScene(void), Ov004_RunWifiScene(void);
extern int Ov003_RunJankenScene(void), func_ov002_0229ad88(void);
extern int Link_GetKind(void),Link_IsConnected(void),Deck_GetCount(void),Scene_ReturnToPrevious(void);
extern void Overlay_Request(int,int,int);
extern void Duel_SetDeck(int,u8 *);
extern int Deck_GetFile(int);
extern char *Deck_GetName(int i);
extern u32 Deck_GetLevel(int);
extern int Deck_Load(Out *,int);
extern void Deck_MakeRandom(Out *,u32);
extern int CardData_SetWork(int);
extern void CardData_Load(int),CardData_Free(void);
extern char *GameText_Get(int id);
extern int func_020aaddc(const char *);
extern void Duelist_AddToRecord(int,int,int),SysWork_SetDuelResult(u32),Duelist_CountDuel(int);
int Duel_RunScene(void) {
 Out *out; char *buffer; u8 *bytes; char *other; Tail *tail; int i; int id; int seed; int temp[15];
 if (Link_GetKind()!=0 && Link_IsConnected()==0) {
  gSharedState.ba0=0;
  if (Link_GetKind()==1) Overlay_Request(4,1,(int)Ov004_RunWirelessScene);
  else Overlay_Request(4,1,(int)Ov004_RunWifiScene);
  return 0;
 }
 switch (gSharedState.ba0) {
 case 0:
  if (Link_GetKind()==0 && gSharedState.b88!=3) {
   CardData_SetWork((int)temp); CardData_Load(0);
   out=data_02104cf8; buffer=data_02104cb0[0]; bytes=(u8 *)&gSharedState; other=data_02104c7a[0]; 
   for (i=0,seed=0,tail=(Tail *)&gSharedState;i<2;i++) {
    char *name;
    if (gSharedState.bc4[i]>=0) {
     id=gSharedState.bc4[i];
     if (!id) { Duel_SetDeck(i,data_02105a4c); gSharedState.ba4=data_0210594c[0x29]; }
     else if (id<Deck_GetCount()) {
      Deck_Load(out,Deck_GetFile(id));
      strcpy(buffer,Deck_GetName(id));
      bytes[0xc02]=gSave.lang;
      gSharedState.ba4=Deck_GetLevel(id);
     } else {
      Deck_MakeRandom(out,gSharedState.c38+seed);
      strcpy(buffer,GameText_Get(0x8cb));
      bytes[0xc02]=gSave.lang;
      gSharedState.ba4=data_0210594c[0x29];
     }
    }
    if (gSharedState.bbc[i]==0) {
     strcpy(other,data_02105989);
     bytes[0xbcc]=gSave.a3c;
    } else {
     if (gSharedState.bbc[i]==0) name=data_02105989;
     else name=GameText_Get(gSharedState.bbc[i]+0x578);
     if ((u32)func_020aaddc(name)>0x18) {
      strncpy(other,name,0x18);
      tail->suffix[0]='.';
      tail->suffix[1]='.';
      tail->suffix[2]=0;
     } else strcpy(other,name);
     bytes[0xbcc]=gSave.lang;
    }
    out++; buffer+=0x1a; bytes++; seed+=1000; other+=0x1a; tail=(Tail *)((char *)tail+0x1a);
   }
   if (gSharedState.c38==0) gSharedState.c38=(u16)gSharedState.f38;
   CardData_Free();
  }
  gSharedState.b90=0; gSharedState.b98=0; gSharedState.b94=0; gSharedState.b9c=0; gSharedState.bb8=0;
  gSharedState.ba0++;
 case 1:
  gSharedState.ba0++;
  if (gSharedState.c48>=2) { Overlay_Request(3,1,(int)Ov003_RunJankenScene); return 0; }
 case 2:
  Overlay_Request(2,-1,(int)func_ov002_0229ad88); gSharedState.ba0++; return 0;
 case 3:
  if (gSharedState.b88!=3 && data_02104cec[gSharedState.c3c]!=1) {
   if (Link_GetKind()==0) {
    if (data_02104c68[1-gSharedState.c3c]!=0) Duelist_AddToRecord(data_02104c68[1-gSharedState.c3c],gSharedState.e5c-1,1);
   } else {
    int n;
    n=gSave.a7c.a<0x3ff?1:0;
    data_021059c8.a+=n;
    switch(gSharedState.e5c) {
    case 1: n=gSave.a7c.b<0x3ff?1:0; data_021059c8.b+=n; break;
    case 2: n=gSave.a7c.c<0xff?1:0; data_021059c8.c+=n; break;
    case 3: n=gSave.a7c.d<0xf?1:0; data_021059c8.d+=n; break;
    }
   }
   gSharedState.c38=(u16)gSharedState.f38;
  }
  if (gSharedState.b9c!=0) {
   gSharedState.ba0=0;
   if (Link_GetKind()!=0) {
    if (Link_GetKind()==1) Overlay_Request(4,1,(int)Ov004_RunWirelessScene);
    else Overlay_Request(4,1,(int)Ov004_RunWifiScene);
    return 0;
   }
   if (gSharedState.b88==3) { Overlay_Request(5,10,(int)Ov010_RunPuzzleScene); return 0; }
   if (data_02104c68[1-gSharedState.c3c]!=0) Duelist_CountDuel(data_02104c68[1-gSharedState.c3c]);
   SysWork_SetDuelResult(gSharedState.b9c-1);
   if (Scene_ReturnToPrevious()!=0) return 0; else return 1;
  }
  gSharedState.b90++;
  if (gSharedState.b90>=3 || gSharedState.bb4==0) gSharedState.b88=2;
  gSharedState.ba0++; return 0;
 case 4:
  Overlay_Request(5,6,(int)Ov006_RunSideExchangeScene); gSharedState.ba0++; return 0;
 case 5:
  gSharedState.ba0=1;
  if (Link_GetKind()!=0) {
   if (Link_GetKind()==1) Overlay_Request(4,1,(int)Ov004_RunWirelessScene);
   else Overlay_Request(4,1,(int)Ov004_RunWifiScene);
  }
  return 0;
 }
 return 1;
}

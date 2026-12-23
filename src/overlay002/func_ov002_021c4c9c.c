#include "game/ov002_core.h"

typedef struct { u32 id:13; u32 rest:19; } Entry;
typedef int (*Ov002Callback)(int);
typedef struct { unsigned id:13; unsigned rest:19; u16 target, position, face, effect; int value; unsigned flags; } Slot;
typedef struct { int life; char pad[16]; u32 count; char pad2[24]; Slot cards[11]; char gap[780]; Entry grave[276]; } Player;
#define PLAYER(x) (*(Player *)(data_ov002_022cf16c+((x)&1)*0x868))
#define W(p) (*(int *)(p))
#define U(p) (*(u32 *)(p))
#define H(p) (*(u16 *)(p))
extern char data_ov002_022cf16c[], data_ov002_022cf178[], data_ov002_022cf188[];
extern char data_ov002_022cf1a4[], data_ov002_022cf1a6[], data_ov002_022cf1a8[], data_ov002_022cf1ac[];
extern char data_ov002_022d016c[];
typedef struct { u16 code; u16 kind:4; u16 flag:4; u16 rest:8; u16 value, next; } Effect;
extern Effect data_ov002_022d0650[];
extern int func_ov002_021b9ecc(int,int);
/* Original supplies fewer arguments than the four-argument thunk definition. */
extern int func_ov002_021c8940();
/* Original supplies fewer arguments than the four-argument thunk definition. */
extern int func_ov002_021c84e0();
extern int func_ov002_021c8e38(int,int,int *);
extern void func_ov002_021c46a8(int,int,Ov002CardStats *);
extern int func_ov002_021c1ad0(int,int);
extern int func_ov002_021c1d4c(int,int);
extern int func_ov002_021b3ecc(int,int,int);
/* Original supplies fewer arguments than the four-argument thunk definition. */
extern int func_ov002_021bb90c();
/* Original supplies fewer arguments than the four-argument thunk definition. */
extern int func_ov002_021bbc58();
/* Original supplies fewer arguments than the four-argument thunk definition. */
extern int func_ov002_021bbd04();
extern int func_ov002_021c325c(int);
extern int func_ov002_021bb91c(int);
extern int func_ov002_021b3314(int,int);
extern int func_ov002_021bd364(int,int);
extern int func_ov002_021bbf98(int);
extern int func_ov002_021bbbc0(int,int,int);
extern int func_ov002_021bd274(int);
extern int func_ov002_021b3618(int,int);
extern int func_ov002_021bc000(int,int (*)(int));
extern int func_ov002_021b9e00(int,int);
extern int func_ov002_021bcf18(int,int,int,int);
extern int func_ov002_021bbc68(int,int,int);
extern int func_ov002_021b8fcc(int,int);
extern int func_ov002_021c32d4(int,Ov002Callback);
extern int func_ov002_021bbf50(int);
extern int func_ov002_021bd4ec(int,int);
extern int func_ov002_021bc07c(u32);
extern int func_ov002_021c2f24(int,int);
extern u32 func_ov002_021c92fc(u32,u32);
extern int func_ov002_021c3350(u32);
extern int func_0202ed90(int);
extern int func_ov002_021c848c(int,int);
extern int func_ov002_021bcf00(int);
extern int func_ov002_021baca8(int,int,int);
extern u32 func_ov002_021c4158(Ov002CardStats *,int,int,int,int);
extern int func_0202f4cc(int);
extern int func_ov002_021c2f90(int,int);
extern int func_0202f500(int);
extern u32 func_ov002_021c3e40(Ov002CardStats *,int,int,int,int);
extern int func_ov002_021b34f4(int,int,int,int);
extern int func_ov002_021b9bd4(int,int);
extern u32 func_0202b8c0(int);
extern u32 func_0202b878(int);
extern int func_ov002_021bc0d4(int,int,int);
extern int func_ov002_021c8950(int,int,int);
extern int func_ov002_021bd5f4(int,int);
extern int func_0202b8f0(int);
extern int func_0202b920(int);
extern int func_ov002_021bb068(int);
extern int func_ov002_021b314c(int,int,int);
extern int func_ov002_021bae7c(int,int,int);
extern int func_0202e79c(int),func_0202eac8(int),func_0202f5cc(int);
void func_ov002_021c4c9c(int self,int slot,Ov002CardStats *ctx) {
 int equipAttack,equipDefense,attack,auraAttack;
 int defense,auraDefense,fieldAttack,fieldDefense,reverse,locked;
 int mode,active,i,j,link;
 char *flags,*presence;
 Ov002CardStats copy;
 int countMatches;
 Effect *event;
 int kind,pos,otherPlayer,value,index;
 ctx->kind=0;ctx->unk08=0;ctx->unk10=0;ctx->baseAttack=0;
 ctx->attack=0;ctx->baseDefense=0;ctx->defense=0;ctx->mask24=0;
 equipAttack=0;equipDefense=0;attack=0;defense=0;auraAttack=0;auraDefense=0;locked=0;ctx->mask28=0;
 ctx->id=func_ov002_021b9ecc(self,slot);
 if(ctx->id==0)return;
 if(slot>=5)return;
 ctx->kind=func_ov002_021c8940(self,slot);
 ctx->unk08=func_ov002_021c8e38(self,slot,&mode);
 ctx->unk10=func_ov002_021c84e0(self,slot);
 ctx->flags=1<<ctx->unk08;
 index=slot*20;
#define off ((self&1)*0x868)
 flags=data_ov002_022cf1ac+off;presence=data_ov002_022cf1a4+off;
 active=H(presence+index)&~((U(flags+index)>>6)&1)&~(((U(flags+index)>>1)|(U(flags+index)>>2))&1);
 if(mode==0&&(ctx->id==0x18c7||ctx->id==0x19ef)&&active)ctx->flags|=0x78;
 func_ov002_021c46a8(self,slot,ctx);
 ctx->attack=ctx->baseAttack;ctx->defense=ctx->baseDefense;
 if(H(presence+index)==0)return;
 ctx->mask24=func_ov002_021c1ad0(self,slot);ctx->mask28=func_ov002_021c1d4c(self,slot);
 reverse=func_ov002_021b3ecc(0,11,0x1257);
 if(active) {
 switch(ctx->id) {
case 0xfb2:
attack+=func_ov002_021bb90c(self,0x11d0)*500;
break;
case 0x1009:
if((U(flags+index)>>5)&1){attack+=100;defense+=100;}
break;
case 0x1116:
attack+=func_ov002_021c325c(self)*100;
break;
case 0x1091:
attack+=func_ov002_021bbc58(0,13)*100;attack+=func_ov002_021bbc58(1,13)*100;
break;
case 0x1128:
{int n=func_ov002_021bb91c(0xfe4)*300;attack+=n;defense+=n;}
break;
case 0x113d:
attack+=func_ov002_021bbc58(0,7)*100;attack+=func_ov002_021bbc58(1,7)*100;
break;
case 0x1193:
attack+=func_ov002_021b3314(self,slot)*500;
break;
case 0x11aa:
{int n=W(data_ov002_022cf178+off)*300;attack+=n;defense+=n;}
break;
case 0x11d0:
attack+=func_ov002_021bb90c(self,0xfb2)*500;
break;
case 0x129e:
case 0x154a:
{for(link=0;link<2;link++){int id;for(i=0;i<PLAYER(link).count;i++){id=PLAYER(link).grave[i].id;if(id==0xfc9||id==0x1278||id==0x142d)attack+=300;}}}
break;
case 0x12a0:
attack+=func_ov002_021bbc58(0,10)*200;attack+=func_ov002_021bbc58(1,10)*200;
break;
case 0x12bb:
ctx->attack=(u16)U(data_ov002_022cf1a8+off+index);ctx->defense=(u16)(U(data_ov002_022cf1a8+off+index)>>16);
break;
case 0x1377:
{int other=1-self;attack+=func_ov002_021bd364(other,1)*500;attack+=func_ov002_021bbc58(other,1)*500;}
break;
case 0x15fc:
for(j=0;j<2;j++){attack+=func_ov002_021bd364(j,1)*500;attack+=func_ov002_021bbc58(j,1)*500;}
break;
case 0x1336:
{int n=W(data_ov002_022cf178+off)*400;attack-=n;defense-=n;}
break;
case 0x133d:
if(func_ov002_021bbf98(1-self)>0)attack-=1000;
break;
case 0x1387:
{int n=W(data_ov002_022cf178+off)*1000;ctx->defense=n;ctx->attack=n;}
break;
case 0x1388:
if((U(flags+index)>>4)&1){int n=W(data_ov002_022cf1a8+off+index);attack+=n;defense+=n;}else{ctx->attack=(u16)U(data_ov002_022cf1a8+off+index);ctx->defense=(u16)(U(data_ov002_022cf1a8+off+index)>>16);}
break;
case 0x13a9:
if(func_ov002_021bbbc0(self,10,slot)==0){ctx->attack=1000;ctx->defense=1000;}
break;
case 0x13ad:
if((U(flags+index)>>5)&1){attack+=500;defense+=500;}
break;
case 0x13e8:
attack-=func_ov002_021bbf98(1-self)*200;
break;
case 0x1437:
if(func_ov002_021bd274(0)!=0||func_ov002_021bd274(1)!=0){ctx->attack=3000;ctx->defense=3000;}
break;
case 0x1484:
if(self==W(data_ov002_022d016c+0xcec)&&W(data_ov002_022d016c+0xcf8)==3)attack+=300;
break;
case 0x1486:
if(self!=W(data_ov002_022d016c+0xcec)&&W(data_ov002_022d016c+0xcf8)==3)attack+=300;
break;
case 0x14ec:
attack+=func_ov002_021bd364(self,17)*200;
break;
case 0x14fc:
{int n=func_ov002_021b3618(self,slot);if(n!=0xffff){func_ov002_021c4c9c((u8)n,(u8)((u16)n>>8),&copy);ctx->attack=copy.attack;locked=1;ctx->defense=copy.defense;}}
break;
case 0x1570:
if(U(data_ov002_022cf178+off)<=1)attack+=400;
break;
case 0x157d:
attack+=func_ov002_021bbbc0(self,1,slot)*500;
break;
case 0x160d:
attack+=func_ov002_021bc000(self,func_0202e79c)*100;
break;
case 0x160f:
attack+=func_ov002_021bc000(self,func_0202e79c)*400;
break;
case 0x1615:
attack+=func_ov002_021b9e00(self,slot)*200;
break;
case 0x1617:
attack+=func_ov002_021b9e00(self,slot)*300;
break;
case 0x1651:
attack+=func_ov002_021bbf98(1-self)*500;
break;
case 0x1654:
case 0x1688:
ctx->attack=W(data_ov002_022cf1a8+off+index);
break;
case 0x16ac:
attack+=func_ov002_021bbbc0(self,7,slot)*500;attack+=func_ov002_021bbc58(1-self,7)*500;
break;
case 0x16c3:
ctx->attack=func_ov002_021c325c(self)*300;
break;
case 0x16ca:
ctx->attack=W(data_ov002_022cf188+off)*400;ctx->defense=W(data_ov002_022cf188+off)*400;
break;
case 0x1742:
{char *p=data_ov002_022cf16c+off;if(((Player *)p)->cards[10].id==0x175e){int n=W(p)-W(data_ov002_022cf16c+((1-self)&1)*0x868);if(n<0)n=0;attack+=n;defense+=n;}}
break;
case 0x1755:
{ctx->attack=func_ov002_021bbc58(1-self,3)*1000+func_ov002_021bbbc0(self,3,slot)*1000;ctx->defense=ctx->attack;}
break;
case 0x1789:
if(W(data_ov002_022cf178+off)==0&&func_ov002_021bcf18(self,0,0,0)==0)attack+=1500;
break;
case 0x17e1:
{attack+=func_ov002_021bbd04(1-self,4)*1000+func_ov002_021bbc68(self,4,slot)*1000;}
break;
case 0x17e3:
case 0x1827:
case 0x1860:
if(func_ov002_021bbd04(self,4)!=0||func_ov002_021bbd04(1-self,4)!=0)attack+=500;
break;
case 0x17eb:
{int n=W(data_ov002_022cf178+off)*400;attack+=n;defense+=n;}
break;
case 0x1809:
if(func_ov002_021b8fcc(self,slot)!=0&&func_ov002_021bb90c(self,0x1807)!=0&&func_ov002_021bb90c(self,0x180b)!=0&&func_ov002_021bb90c(self,0x180c)!=0)ctx->attack=3000;
break;
case 0x1817:
attack+=func_ov002_021b9e00(self,slot)*500;
break;
case 0x17c2:
case 0x1894:
attack+=func_ov002_021bd364(self,1)*300;
break;
case 0x18c3:
{int counts[2]={0,0};for(i=0;i<=4;i++){if(func_ov002_021b9ecc(self,i)==0x18c3&&((Player *)(data_ov002_022cf16c+off))->cards[i].face!=0)counts[((Player *)(data_ov002_022cf16c+off))->cards[i].position]++;}if(counts[1]==0)attack+=counts[0]*1000;if(counts[0]==0)defense+=counts[1]*1000;}
break;
case 0x190f:
if(W(data_ov002_022cf178+off)==0)attack+=1000;
break;
case 0x1943:
case 0x1a00:
attack+=func_ov002_021c32d4(self,func_0202eac8)*300;
break;
case 0x194c:
attack+=func_ov002_021bbf50(1-self)*200;attack-=(func_ov002_021bbf50(self)-1)*500;
break;
case 0x1983:
attack+=func_ov002_021b9e00(self,slot)*500;
break;
case 0x19a3:
attack+=func_ov002_021bd4ec(self,4)*1000;
break;
case 0x19be:
{int n=func_ov002_021bbc58(1-self,7);int m=func_ov002_021bbbc0(self,7,slot);attack=(m+n)*100;defense=attack;}
break;
case 0x19c4:
{int n=func_ov002_021bc07c(1);int m=func_ov002_021bc07c(0);ctx->defense=(m+n)*500;ctx->attack=ctx->defense;}
break;
case 0x19cc:
attack+=func_ov002_021c2f24(self,0x1919)*300;
break;
case 0x19d1:
attack+=func_ov002_021c2f24(self,ctx->id)*500;
break;
case 0x19d3:
if(W(data_ov002_022cf1a8+off+index)&1)attack+=1000;
break;
case 0x19d6:
attack+=func_ov002_021c2f24(self,0x19cb)*500;
break;
case 0x19ef:
{otherPlayer=1-self;countMatches=0;for(i=0;i<=4;i++){if(PLAYER(otherPlayer).cards[i].id!=0&&PLAYER(otherPlayer).cards[i].face!=0){u32 mask=func_ov002_021c92fc(otherPlayer,i);if(ctx->flags&mask)countMatches++;}}attack+=countMatches*300;}
break;
case 0x19f5:
attack=W(data_ov002_022cf188+off)*300;defense=attack;
break;
case 0x19f6:
{int n=func_ov002_021c3350(1);int m=func_ov002_021c3350(0);ctx->defense=(m+n)*100;ctx->attack=ctx->defense;}
break;
case 0x19f7:
{int n=func_ov002_021c3350(1);int m=func_ov002_021c3350(0);ctx->defense=(m+n)*200;ctx->attack=ctx->defense;}
break;
case 0x19f8:
{int n=func_ov002_021c3350(1);int m=func_ov002_021c3350(0);ctx->defense=(m+n)*300;ctx->attack=ctx->defense;}
break;
case 0x1a05:
{ctx->attack=0;for(i=0;i<=4;i++){if(i!=slot&&((Player *)(data_ov002_022cf16c+off))->cards[i].id!=0&&((Player *)(data_ov002_022cf16c+off))->cards[i].face!=0&&func_0202ed90(func_ov002_021b9ecc(self,i))!=0)ctx->attack+=func_ov002_021c848c(self,i);}ctx->defense=ctx->attack;}
break;
case 0x1a6f:
{int n=func_ov002_021bcf00(0);int m=func_ov002_021bcf00(1);attack=(n+m)*400;}
break;
case 0x1a75:
attack=func_ov002_021bcf00(1-self)*400;
break;
case 0x1ab1:
attack=func_ov002_021c325c(self)*100;
break;
case 0x1b16:
if(func_ov002_021bc000(self,func_0202f5cc)!=0)attack=2000;
break;
case 0x1b4d:
{int a=W(data_ov002_022cf16c+off);int b=W(data_ov002_022cf16c+((1-self)&1)*0x868);if(b>a)attack=b-a;}
break;
case 0x1b7e:
attack=func_ov002_021bbd04(self,6)*500;
break;
 } }
 switch(ctx->id){case 0x1782:if((ctx->mask24&1)<=0){for(i=5;i<=10;i++){if(func_ov002_021baca8(self,i,0x1843)!=0&&func_ov002_021b3ecc(self,i,0x1843)!=0)ctx->attack=3000;}}break;case 0x19ed:locked=1;break;}
 for(i=0;i<2;i++) {
 for(j=0;j<10;j++){if(PLAYER(i).cards[j].id!=0){u32 f=PLAYER(i).cards[j].flags;int enabled=PLAYER(i).cards[j].face;enabled&=~((f>>6)&1);if(enabled&~(((f>>1)|(f>>2))&1)){u32 n=func_ov002_021c4158(ctx,i,j,self,slot);auraAttack+=(short)(u16)n;auraDefense+=(short)(u16)(n>>16);}}}}
 if(func_0202f4cc(ctx->id)!=0)auraAttack+=func_ov002_021c2f90(self,0x1aaa)*300;
 if(func_0202f500(ctx->id)!=0){auraAttack+=func_ov002_021c2f90(0,0x1b2a)*300;auraAttack+=func_ov002_021c2f90(1,0x1b2a)*300;}
 fieldDefense=0;fieldAttack=0;
 for(i=0;i<2;i++){if(PLAYER(i).cards[10].id!=0){u32 f=PLAYER(i).cards[10].flags;int enabled=PLAYER(i).cards[10].face;enabled&=~((f>>6)&1);if((enabled&~(((f>>1)|(f>>2))&1))&&(ctx->mask24&((self!=i)+1))<=0){u32 n=func_ov002_021c3e40(ctx,i,10,self,slot);fieldAttack+=(short)(u16)n;fieldDefense+=(short)(u16)(n>>16);if(func_ov002_021b34f4(self,slot,i,10)==0){auraAttack+=fieldAttack;auraDefense+=fieldDefense;fieldDefense=0;fieldAttack=0;}}}}
 link=H(data_ov002_022cf1a6+off+index);
 while(link!=0){event=&data_ov002_022d0650[link];u16 code=event->code;kind=event->kind;value=event->value;int side=(unsigned char)code;pos=(unsigned char)(code>>8);link=event->next;
 switch(kind){case 1:case 2:case 3:case 4:
 switch(code){
case 0x1482:
case 0x1492:
case 0x1520:
case 0x16c4:
case 0x16ce:
case 0x1737:
case 0x17bc:
case 0x1835:
case 0x1882:
case 0x18ca:
case 0x1945:
case 0x1996:
case 0x19a5:
case 0x1a7a:
attack+=event->value;
break;
case 0x1a1c:
case 0x1a32:
attack+=400;
break;
case 0x12f1:
case 0x1397:
case 0x147a:
case 0x1645:
case 0x1704:
case 0x1862:
case 0x1875:
case 0x188f:
case 0x18ae:
case 0x1941:
case 0x1952:
case 0x1a0f:
case 0x1aef:
attack+=500;
break;
case 0x10ac:
case 0x1329:
case 0x154d:
case 0x172b:
attack+=700;
break;
case 0x14a7:
case 0x1a60:
attack+=800;
break;
case 0x1184:
case 0x12ac:
case 0x1507:
case 0x1508:
case 0x164d:
case 0x1690:
case 0x17ed:
case 0x182d:
case 0x1a1d:
case 0x1a61:
attack+=1000;
break;
case 0x17c9:
attack+=3000;
break;
case 0x13ee:
case 0x1446:
case 0x14a6:
case 0x19b4:
attack-=value;
break;
case 0x147d:
attack-=200;
break;
case 0x13cb:
case 0x160e:
case 0x1644:
attack-=500;
break;
case 0x12f2:
defense+=500;
break;
case 0x132a:
defense+=700;
break;
case 0x1330:
defense-=500;
break;
case 0x12cf:
case 0x16e3:
attack+=value;defense+=value;
break;
case 0x1009:
attack+=100;defense+=100;
break;
case 0x1527:
case 0x19f7:
attack+=300;defense+=300;
break;
case 0x19f8:
attack+=500;defense+=500;
break;
case 0x14b9:
attack+=700;defense+=700;
break;
case 0x14d7:
attack+=1000;defense+=1000;
break;
case 0x12d0:
case 0x14be:
attack-=value;defense-=value;
break;
case 0x15a6:
attack-=500;defense-=500;
break;
case 0x167b:
case 0x1763:
case 0x1863:
ctx->defense=value;defense=equipDefense=auraDefense=0;
break;
case 0x1819:
if(value!=0){ctx->attack=3000;attack=0;}
break;
case 0x1840:
ctx->attack=2700;attack=0;
break;
case 0x190e:
ctx->attack=2000;attack=equipAttack=auraAttack=0;
break;
case 0x1aca:
ctx->attack=value;attack=0;{Effect *next=&data_ov002_022d0650[event->next];ctx->defense=next->value;link=next->next;}
break;
case 0x10c6:
if(!locked){ctx->defense=(ctx->defense+defense+equipDefense+auraDefense+1)>>1;defense=equipDefense=auraDefense=0;}
break;
case 0x1153:
if(!locked){if(value)ctx->attack=(ctx->attack+attack+equipAttack+auraAttack)*2;else ctx->attack=(ctx->attack+attack+equipAttack+auraAttack+1)>>1;attack=equipAttack=auraAttack=0;}
break;
case 0x1337:
if(!locked)ctx->attack=ctx->baseAttack*2;
break;
case 0x1391:
{int n=(value/2)*10;if(value&1)attack+=n;else if(!locked){ctx->attack=n;attack=equipAttack=auraAttack=0;}}
break;
case 0x1409:
case 0x1445:
if(!locked){int n=value*10;ctx->attack=n;attack=equipAttack=auraAttack=0;}
break;
case 0x14eb:
if(!locked)ctx->attack=(ctx->baseAttack+1)>>1;
break;
case 0x15f8:
if(!locked)ctx->attack=(ctx->baseAttack+1)>>1;
break;
case 0x19ab:
case 0x1a31:
if(!locked){ctx->attack=value;attack=equipAttack=auraAttack=0;}
break;
case 0x13ad:
case 0x13b0:
case 0x13b4:
if(kind==3){attack-=500;defense-=500;}
break;
case 0x13b2:
if(kind==3)attack+=1000;
break;
case 0x153d:
switch(value){case 1:attack+=200;break;case 2:defense+=500;break;}
break;
case 0x17ab:
ctx->attack+=reverse?-1000:1000;ctx->defense+=reverse?-1000:1000;
break;
case 0x17ac:
ctx->attack+=reverse?-2000:2000;ctx->defense+=reverse?-2000:2000;
break;
case 0x1890:
if(value!=1&&W(data_ov002_022d016c+0xcf8)==3)attack+=value;
break;
case 0x18f2:
attack+=(short)value;
break;
case 0x18fe:
if((ctx->mask24&1)<=0)attack+=ctx->baseAttack;
break;
case 0x154c:
attack-=400;
break;
case 0x157b:
attack-=800;
break;
case 0x17b3:
ctx->defense=0;
break;
case 0x192d:
attack+=1500;
break;
} break;
 case 5:if(code==0x13a6){ctx->attack=1000;ctx->defense=1000;}break;
 case 6:case 7:case 8:case 9: {

 if(PLAYER(side).cards[pos].id!=0&&!((PLAYER(side).cards[pos].flags>>6)&1)){
 switch(func_ov002_021b9ecc(side,pos)){
 case 0xff9:if(ctx->kind==2){auraAttack+=200;auraDefense+=200;}break;
 case 0x1243:if((ctx->mask28&2)<=0)auraAttack-=700;break;
 case 0x13f9:if((ctx->mask28&2)<=0){ctx->attack=0;attack=equipAttack=auraAttack=0;}break;
 case 0x175d:
 if(!locked&&(ctx->mask24&1)<=0){Effect *a=&data_ov002_022d0650[event->next];Effect *b=&data_ov002_022d0650[a->next];if(a->code==0x175d&&b->code==0x175d){ctx->attack=a->value;attack=equipAttack=auraAttack=0;ctx->defense=b->value;defense=equipDefense=auraDefense=0;}}break;
 case 0x180f:if((ctx->mask28&((self!=side)+1))<=0)auraAttack-=func_ov002_021b9bd4(side,pos)*500;break;
 case 0x1843:if(self==side&&(ctx->mask24&((self!=side)+1))<=0){ctx->attack=3000;attack=0;}break;
 case 0x184b:if((ctx->mask28&((self!=side)+1))<=0)auraAttack+=500;break;
 case 0x18d3:if((ctx->mask24&1)<=0){int i,count=0;int all=1;for(i=0;i<=4;i++){if(PLAYER(side).cards[i].id!=0){count++;if(PLAYER(side).cards[i].position==0)all=0;}}if(count>=2&&all)auraDefense+=700;}break;
 case 0x1a7c:if((ctx->mask24&((self!=side)+1))<=0&&event->flag!=0)auraAttack+=value;break;
 }
 if(func_0202b8c0(PLAYER(side).cards[pos].id)==2){auraAttack+=fieldAttack;auraDefense+=fieldDefense;fieldAttack=fieldDefense=0;}
 } } break;
 case 10:case 11:{
 int id=PLAYER(side).cards[pos].id;
 if(id!=0&&PLAYER(side).cards[pos].face!=0&&!((PLAYER(side).cards[pos].flags>>6)&1)){
 switch(func_0202b878(id)){
 case 23:if((ctx->mask28&((self!=side)+1))<=0)break;continue;
 default:if((ctx->mask24&((self!=side)+1))<=0)break;continue;
 }
 switch(id){
case 0x1496:
case 0x165c:
case 0x193a:
equipAttack+=300;
break;
case 0x10dd:
case 0x10e3:
case 0x1231:
case 0x14ed:
case 0x1514:
case 0x165e:
case 0x165f:
case 0x19b0:
case 0x1a69:
equipAttack+=500;
break;
case 0x10d8:
case 0x10e7:
case 0x1234:
case 0x1242:
case 0x1392:
case 0x1467:
case 0x16cc:
equipAttack+=700;
break;
case 0x13f6:
case 0x150c:
case 0x1989:
case 0x19d8:
equipAttack+=800;
break;
case 0x10d6:
equipAttack+=1000;
break;
case 0x143c:
equipAttack+=PLAYER(side).cards[pos].value;
break;
case 0x10df:
equipDefense+=800;
break;
case 0x10d3:
case 0x10d5:
case 0x10d7:
case 0x10da:
case 0x10dc:
case 0x10de:
case 0x10e1:
case 0x10e2:
case 0x10e5:
case 0x10e8:
case 0x10e9:
case 0x10eb:
case 0x10ec:
case 0x10ed:
case 0x10ee:
case 0x1238:
equipAttack+=300;equipDefense+=300;
break;
case 0x10e0:
equipAttack+=700;equipDefense+=700;
break;
case 0x17fa:
case 0x17fb:
equipAttack+=1500;equipDefense+=1500;
break;
case 0x13e3:
case 0x1661:
equipAttack-=500;
break;
case 0x10d4:
case 0x10d9:
case 0x10db:
case 0x10ea:
case 0x12ee:
case 0x12ef:
equipAttack+=400;equipDefense-=200;
break;
case 0x13f4:
equipAttack+=1000;equipDefense-=1000;
break;
case 0x1237:
if(!locked){if(PLAYER(side).life<PLAYER(1-side).life)ctx->attack=ctx->baseAttack*2;if(PLAYER(side).life>PLAYER(1-side).life)ctx->attack=(ctx->baseAttack+1)>>1;}
break;
case 0x12c6:
if(ctx->kind==7){switch(PLAYER(side).cards[pos].value){case 1:equipAttack+=700;break;case 2:equipDefense+=700;break;}}
break;
case 0x130d:
if(ctx->kind!=7)equipAttack-=func_ov002_021b9bd4(side,pos)*300;
break;
case 0x131a:
equipAttack+=700-func_ov002_021b9bd4(side,pos)*200;
break;
case 0x145c:
equipAttack+=func_ov002_021bc0d4(side,1,0)*800;equipDefense+=func_ov002_021bc0d4(side,1,0)*800;
break;
case 0x145d:
equipAttack+=func_ov002_021bcf00(side)*500;equipDefense+=func_ov002_021bcf00(side)*500;
break;
case 0x149f:
if(func_ov002_021c8950(self,slot,PLAYER(side).cards[pos].target)==15){equipAttack+=500;equipDefense+=500;}
break;
case 0x17a0:
equipAttack+=PLAYER(side).cards[pos].value*1000;
break;
case 0x1959:
equipAttack+=func_ov002_021bd5f4(self,slot)*800;
break;
case 0x15b0:
case 0x15ce:
case 0x194b:
if(kind==11){equipAttack+=400;equipDefense+=400;}
break;
case 0x15b3:
if(kind==11){equipAttack+=600;equipDefense+=600;}
break;
case 0x15cf:
if(kind==11){equipAttack+=900;equipDefense+=900;}
break;
case 0x15d1:
case 0x1825:
if(kind==11){equipAttack+=500;equipDefense+=500;}
break;
case 0x1620:
equipAttack+=3000;
break;
case 0x1917:
if(kind==11)equipAttack+=2500;
break;
case 0x1309:
equipAttack+=500;equipDefense+=500;
break;
case 0x1318:
equipAttack-=500;equipDefense-=500;
break;
case 0x1625:
equipAttack+=400;
break;
case 0x165d:
equipAttack-=1000;
break;
case 0x1660:
equipDefense+=500;
break;
case 0x1842:
equipAttack-=300;
break;
case 0x1aba:
equipAttack+=600;
break;
}
 }
 if(ctx->id==0x10bc&&PLAYER(side).cards[pos].id==0x0fee){ctx->attack=0;ctx->defense=2000;}
 }break;
 case 13:
 switch(ctx->id){case 0x1281:case 0x1284:{

 if(PLAYER(side).cards[pos].face!=0){int id=PLAYER(side).cards[pos].id;switch(id){
 case 0x1472:ctx->attack=1600;ctx->defense=1800;break;
 case 0x1636:ctx->attack=0;ctx->defense=3000;break;
 case 0x172f:ctx->attack=1800;ctx->defense=500;break;
 case 0x1809:ctx->attack=0;ctx->defense=2000;break;
 default:ctx->attack=func_0202b8f0(id);ctx->defense=func_0202b920(id);break;
 }}else{ctx->attack=0;ctx->defense=0;}
 attack=0;defense=0;
 }break;
 case 0x1aae:case 0x1aaf:case 0x1ab0:case 0x1ab1:
 equipAttack+=func_0202b8f0(PLAYER(side).cards[pos].id);break;
 }break;
 case 12:{
 if(PLAYER(side).cards[pos].id!=0&&!((PLAYER(side).cards[pos].flags>>6)&1)&&(ctx->mask24&((self!=side)+1))<=0)equipAttack+=200;
 }break;
 }
 }
 if(!locked){
 if(reverse){ctx->attack-=attack+equipAttack+auraAttack;ctx->defense-=defense+equipDefense+auraDefense;}
 else{ctx->attack+=attack+equipAttack+auraAttack;ctx->defense+=defense+equipDefense+auraDefense;}
 if(func_ov002_021bb068(0x1951)!=0&&(ctx->kind==4||(ctx->flags&16)))ctx->attack=0;
 if(func_ov002_021baca8(self,slot,0x1955)!=0&&func_ov002_021bbf98(1-self)==2)ctx->attack*=2;
 {int n=func_ov002_021b314c(self,slot,0x1381);for(i=0;i<n;i++)ctx->attack=(ctx->attack+1)>>1;}
 {int i,n=func_ov002_021bae7c(1-self,0x1905,-1);n+=func_ov002_021bae7c(self,0x1905,slot);for(i=0;i<n;i++){ctx->attack=(ctx->attack+1)>>1;ctx->defense=(ctx->defense+1)>>1;}}
 }
 if(ctx->attack<0)ctx->attack=0;
 if(ctx->defense<0)ctx->defense=0;
}

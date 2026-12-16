typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Card { u32 id:13; u32 lo:1; u32 middle:8; u32 hi:8; u32 end:2; };
union Event { u32 value; struct EventBits { u32 index:9; u32 side:1; u32 yes:1; u32 other:1; u32 kind:4; u32 rest:16; } b; };
struct Player { char pad[0xf8]; struct Card card; char tail[0x76c]; };
struct Global { char pad[0xcec]; int side; char gap[8]; int flag; };
extern struct Player data_ov002_022cf16c[];
extern struct Global data_ov002_022d016c;
extern unsigned int func_0202b878(int id);
extern int func_0202e234(int x);
extern int func_0202e2c8(int unused0);
extern int func_0202e2f8(int unused0);
extern int func_0202e42c(int x);
extern int func_ov002_021ba294(int player,int arg1);
extern int func_ov002_021baca8(int a0,int a1,int a2);
extern int func_ov002_021bd85c(int a,int b);
extern int func_ov002_021ca5bc(int arg0);
extern void func_ov002_021d479c(u16 a0,u16 a1,u16 a2,u16 a3);
extern void func_ov002_021df62c(int arg0,int arg1,int idx);
/* The thunk forwards a player index in r0, despite its existing pointer annotation. */
extern void func_ov002_021e276c(int self,int a,int b,int c);
extern void func_ov002_021e2d94(int arg0,int arg1,int arg2,int arg3);
extern int func_ov002_021e30b4(int arg0,int arg1,int arg2);
extern void func_ov002_02244fe4(int a,u32 b);
void func_ov002_021e1c8c(int side,int tag,int unused,struct Card *card,int mode) {
 int active;
 int id=card->id;
 int owner=card->lo;
 int disabled=func_ov002_021ca5bc(card->lo+(card->hi<<1))==0;


 int pending;
 active=0;
 if (!disabled) active=func_0202e2f8(id)==0;
 union Event event={0};
 pending=0;
 event.b.index=card->lo+(card->hi<<1);
 event.b.side=side;
 event.b.yes=1;
 event.b.other=side^mode;
 event.b.kind=disabled ? 15 : 14;

 func_ov002_021d479c((u16)((side?0x8000:0)|0x31),(u16)tag,(u16)((u8)event.b.kind|((u8)(mode&15)<<8)),(u16)event.b.index);
 switch(id) {
 case 0x106d:
 if(!disabled && mode && tag==13) pending=1;
 break;
 case 0x1793: case 0x1794: case 0x1799:
 if(!disabled && mode && tag==11 && owner==side) pending=1;
 break;
 case 0x179a: case 0x1828: case 0x1946:
 if(!disabled && tag==11) pending=1;
 break;
 case 0x1653: case 0x1655:
 if(!disabled && mode && owner==side) pending=1;
 break;
 case 0x1185: case 0x12a2: case 0x1309: case 0x13e3: case 0x14e9: case 0x163f: case 0x1687: case 0x16f5: case 0x17c5: case 0x19fe: case 0x1a8f: case 0x1aba:
 if(!disabled) pending=1;
 break;
 case 0x1a62:
 if(!disabled) {
 u8 n=(owner==data_ov002_022d016c.side)+1;
 func_ov002_021e276c(owner,(u16)id,(u16)(1|(n<<4)),(u16)(card->lo+(card->hi<<1)));
 }
 break;
 }
 if(id==0x18aa && func_ov002_021ba294(side,0x1445)>=0) {
 func_ov002_021e30b4(((side<<31)&0x80000000)|0x3c501445,0,event.value);
 }
 if(active && func_0202e234(id) && func_0202e42c(id)) {
 int i;
 for(i=0;i<2;i++) {
 if(func_ov002_021baca8(i,10,0x169f)) {
 func_ov002_021e30b4((((u32)i<<31)&0x80000000)|0x3c000000|(((owner!=i)<<24)&0x1000000)|0x2a169f,(u16)(data_ov002_022cf16c[i&1].card.lo+(data_ov002_022cf16c[i&1].card.hi<<1)),event.value);
 }
 }
 }
 if(active && func_0202e2c8(id)) {
 int i;
 for(i=0;i<2;i++) {
 if(func_ov002_021baca8(i,10,0x187f)) {
 func_ov002_021e30b4((((u32)i<<31)&0x80000000)|0x3c000000|(((owner!=i)<<24)&0x1000000)|0x2a187f,(u16)(data_ov002_022cf16c[i&1].card.lo+(data_ov002_022cf16c[i&1].card.hi<<1)),event.value);
 }
 }
 }
 if(func_0202b878(id)==9 && active) {
 int i;
 for(i=0;i<=4;i++) {
 if(func_ov002_021baca8(owner,i,0x1a8d)) func_ov002_021e2d94(owner,i,5,1);
 }
 }
 { int allowed=func_ov002_021bd85c(id,card->lo+(card->hi<<1))==0;
 switch(id) {
 case 0x14a5:
 if(allowed && active) {
 func_ov002_021df62c(owner,14,card->lo+(card->hi<<1));
 func_ov002_021e276c(owner,(u16)id,1,(u16)(card->lo+(card->hi<<1)));
 }
 break;
 case 0x16f9:
 if(allowed && active) func_ov002_021e276c(owner,(u16)id,1,(u16)(card->lo+(card->hi<<1)));
 break;
 case 0x1466:
 if(side==owner && active && mode) func_ov002_021e276c(side,(u16)card->id,1,(u16)(card->lo+(card->hi<<1)));
 break;
 case 0x1522:
 if(side==owner && active && mode) {
 int n;
 if(owner==data_ov002_022d016c.side) n=(data_ov002_022d016c.flag!=0)<<1; else n=1;
 func_ov002_021e276c(owner,(u16)id,(u16)(1|((u8)(n&15)<<4)),(u16)(card->lo+(card->hi<<1)));
 }
 break;
 case 0x185c:
 if(active) {
 int n;
 if(owner==data_ov002_022d016c.side) n=(data_ov002_022d016c.flag!=0)<<1; else n=1;
 func_ov002_021e276c(owner,(u16)id,(u16)(1|((u8)(n&15)<<4)),(u16)(card->lo+(card->hi<<1)));
 }
 break;
 }
 }
 if(pending) func_ov002_021e30b4(((owner<<31)&0x80000000)|0x3c4e0000|(u16)id,(u16)(card->lo+(card->hi<<1)),event.value);
 func_ov002_02244fe4(30,event.value);
}

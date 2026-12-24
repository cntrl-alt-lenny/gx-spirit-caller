typedef unsigned short u16;
typedef unsigned int u32;
struct Packed { u16 player:1; u16 kind:5; u16 index:8; u16 flag14:1; u16 flag15:1; };
struct Card { u32 id:13; u32 side:1; u32 other:8; u32 pos:8; u32 top:2; };
struct State { u16 f0,f2,f4,f6; char pad[0x804]; int active,phase,count; struct Card card; };
struct PlayerWord { int value; char pad[0x864]; };
struct Player { char pad[0x260]; int card; char tail[0x604]; };
extern struct State data_ov002_022ce870;
extern struct PlayerWord data_ov002_022cf09c[], data_ov002_022cf0ac[], data_ov002_022cf098[];
extern struct Player data_ov002_022cf08c[];
extern int data_ov002_022cf088;
extern u32 data_ov002_022d008c[];
extern void Ov002_CopyCardWord(int *dst,const int *src);
extern int func_ov002_021ba40c(int arg0);
extern int func_ov002_021c97ac(int player,int kind,int extra);
extern void Ov002_SetPlayerFlag(int arg0,int arg1,int arg2);
extern int func_ov002_0229acd0(int cmd,...);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandDrawCards(void) {
 int player, f2, offset;
 struct Packed b,a;
 player=(data_ov002_022ce870.f0&0x8000)?1:0;
 f2=data_ov002_022ce870.f2;
 switch(data_ov002_022ce870.phase) {
 case 0:
  if(data_ov002_022ce870.f4==0) {data_ov002_022ce870.active=0;return;}
  offset=(player&1)*0x868;
  if(*(int *)((char *)data_ov002_022cf09c+offset)==0) {
   *(int *)((char *)data_ov002_022cf0ac+offset)=1;
   data_ov002_022ce870.active=0;return;
  }
  data_ov002_022ce870.phase++;
  if(data_ov002_022d008c[0x33e]==7 && f2==0) return;
  func_ov002_0229acd0(0x3f,player,data_ov002_022ce870.f4,f2);
  break;
 case 1:
  if(Ov002_IsScreenCommandBusy(0x3f)) return;
  offset=(player&1)*0x868;
  if(*(int *)((char *)data_ov002_022cf09c+offset)==0) {
   *(int *)((char *)data_ov002_022cf0ac+offset)=1;
   data_ov002_022ce870.active=0;return;
  }
  Ov002_CopyCardWord(&data_ov002_022cf088,(int *)((char *)data_ov002_022cf08c+offset+0x260));
  func_ov002_021ba40c(player);
  b.player=(u16)player;
  a.player=(u16)player;
  b.kind=13;
  a.kind=11;
  b.index=0;
  a.index=(u16)(*(int *)((char *)data_ov002_022cf098+offset)-1);
  a.flag15=0;
  b.flag15=0;
  b.flag14=0;
  a.flag14=(u16)func_ov002_021c97ac(a.player,a.kind,a.index);
  func_ov002_0229acd0(0x18,(u16)(data_ov002_022ce870.card.pos*2+data_ov002_022ce870.card.side),*(u16 *)&b,*(u16 *)&a);
  data_ov002_022ce870.phase++;
  break;
 case 2:
  if(--data_ov002_022ce870.f4) {data_ov002_022ce870.phase--;return;}
  if((data_ov002_022d008c[0x34]>>2)&1) Ov002_SetPlayerFlag(player,2,1);
  data_ov002_022ce870.active=0;
  break;
 }
}

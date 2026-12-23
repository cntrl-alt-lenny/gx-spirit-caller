#include "../game/ov002_selection.h"

extern struct { u32 phase:8; u32 mask:8; u32 rest:16; } data_ov002_022cd238;
struct Work { char pad[0x494]; int start; u16 cards[128]; char pad2[0x10c]; int count; int unused; u32 done; int unused2; int list[3]; };
extern struct Work data_ov002_022ce1a8;
extern u16 data_ov002_022ce640[];
extern int data_ov002_022cd664[];
struct Duel { char pad[0xcec]; int side; char pad2[0x80]; int player; int a; int b; };
extern struct Duel data_ov002_022d008c;
struct Card { u32 id:13; u32 flag:1; u32 spare:8; u32 num:8; u32 rest:2; int other[4]; };
struct Player { char pad[0x30]; struct Card card[11]; char pad2[0x75c]; };
extern struct Player data_ov002_022cf08c[];
extern int func_0202ecb0(int id);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021b939c(int a);
extern int func_ov002_021b9dec(int a, int b);
extern int func_ov002_021de4e4(int a, int b, int c);
extern int func_ov002_021de958(int p, int slot, int q, u16 val);
extern int func_ov002_021e277c(int arg0);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_ov002_022749f0(int a, int b, int c);
extern void func_ov002_022903f0(int a, int b, int callback);
int func_ov002_02274ad0(void) {
 int i, j, value, player, slot, card, packed;
 switch(data_ov002_022cd220.phase) {
 case 0:
 data_ov002_022cd220.part1=0;
 data_ov002_022ce1a8.count=2;
 switch(data_ov002_022cd220.card) {
 case 0x15b1: data_ov002_022ce1a8.list[0]=0x1580; data_ov002_022ce1a8.list[1]=0x15b0; break;
 case 0x15b4: data_ov002_022ce1a8.list[0]=0x1580; data_ov002_022ce1a8.list[1]=0x15b0; data_ov002_022ce1a8.list[2]=0x15b3; data_ov002_022ce1a8.count=3; break;
 case 0x15f9: data_ov002_022ce1a8.list[0]=0x1580; data_ov002_022ce1a8.list[1]=0x15b3; break;
 case 0x15fa: data_ov002_022ce1a8.list[0]=0x15b0; data_ov002_022ce1a8.list[1]=0x15b3; break;
 case 0x1953: data_ov002_022ce1a8.list[0]=0x1947; data_ov002_022ce1a8.list[1]=0x194b; break;
 case 0x1954: data_ov002_022ce1a8.list[0]=0x1953; data_ov002_022ce1a8.list[1]=0x15b4; break;
 case 0x1a6d: data_ov002_022ce1a8.list[0]=0x19fd; data_ov002_022ce1a8.list[1]=0x1a74; break;
 case 0x1a6e: data_ov002_022ce1a8.list[0]=0x19fd; data_ov002_022ce1a8.list[1]=0x1a70; break;
 case 0x1a6f: data_ov002_022ce1a8.list[0]=0x19fd; data_ov002_022ce1a8.list[1]=0x1a75; break;
 case 0x1b4c: data_ov002_022ce1a8.list[0]=0x19fd; data_ov002_022ce1a8.list[1]=0x1a73; break;
 case 0x1b4d: data_ov002_022ce1a8.list[0]=0x19fd; data_ov002_022ce1a8.list[1]=0x1a71; break;
 case 0x1b4e: data_ov002_022ce1a8.list[0]=0x19fd; data_ov002_022ce1a8.list[1]=0x1a72; break;
 }
 data_ov002_022ce1a8.done=0;
 if(func_0202ecb0(data_ov002_022cd220.card)) func_ov002_021ae320(data_ov002_022cd220.player,0x4c);
 else func_ov002_021ae320(data_ov002_022cd220.player,0x46);
 data_ov002_022cd238.phase++;
 return 0;
 case 1:
 if(data_ov002_022cd664[data_ov002_022cd220.player]==1) func_ov002_022903f0(data_ov002_022cd220.player,data_ov002_022cd220.card,(int)func_ov002_022749f0);
 else func_ov002_02259204((int)func_ov002_022749f0);
 data_ov002_022cd238.phase++;
 return 0;
 case 2:
 if(func_ov002_0225930c()) {
 player=data_ov002_022d008c.player;
 slot=data_ov002_022d008c.a+data_ov002_022d008c.b;
 card=func_ov002_021b9dec(player,slot);
 value=data_ov002_022cf08c[player & 1].card[slot].num*2+data_ov002_022cf08c[player & 1].card[slot].flag;
 for(i=0;i<data_ov002_022ce1a8.count;i++) if(card==data_ov002_022ce1a8.list[i]) data_ov002_022ce1a8.list[i]=0;
 data_ov002_022ce640[(data_ov002_022ce1a8.start+*(volatile u32 *)&data_ov002_022ce1a8.done)&127]=value;
 data_ov002_022ce1a8.done++;
 if(data_ov002_022ce1a8.done<data_ov002_022ce1a8.count) data_ov002_022cd238.phase--;
 else data_ov002_022cd238.phase++;
 return 0;
 }
 data_ov002_022cd220.phase=0;
 return 0;
 case 3:
 if(data_ov002_022ce1a8.done==data_ov002_022ce1a8.count) {
 for(i=0;i<data_ov002_022ce1a8.count-1;i++) {
 packed=func_ov002_021b939c(data_ov002_022ce1a8.cards[(data_ov002_022ce1a8.start+i)&127]);
 for(j=1;j<data_ov002_022ce1a8.count;j++) {
 value=func_ov002_021b939c(data_ov002_022ce1a8.cards[(data_ov002_022ce1a8.start+j)&127]);
 if((u32)((u16)packed>>8 &255)>(u32)((u16)value>>8 &255)) {
 u16 temp;
 packed=value;
 temp=data_ov002_022ce1a8.cards[(data_ov002_022ce1a8.start+i)&127];
 data_ov002_022ce1a8.cards[(data_ov002_022ce1a8.start+i)&127]=data_ov002_022ce1a8.cards[(data_ov002_022ce1a8.start+j)&127];
 data_ov002_022ce1a8.cards[(data_ov002_022ce1a8.start+j)&127]=temp;
 }
 }
 }
 }
 data_ov002_022ce1a8.done--;
 value=func_ov002_021b939c(data_ov002_022ce640[(data_ov002_022ce1a8.start+data_ov002_022ce1a8.done)&127]);
 slot=((u16)value>>8 &255)+(u16)((u32)value>>16);
 if(slot<=10) {
 if(func_0202ecb0(data_ov002_022cd220.card)) {
 player=data_ov002_022cd220.player;
 data_ov002_022cd238.mask |= 1<<data_ov002_022cf08c[player & 1].card[slot].flag;
 func_ov002_021de958(player,slot,0,0);
 } else func_ov002_021de4e4(data_ov002_022cd220.player,slot,0);
 }
 if(data_ov002_022ce1a8.done==0) {
 for(i=0;i<2;i++) {
 player=data_ov002_022d008c.side ^ i;
 if((data_ov002_022cd220.part1>>player)&1) func_ov002_021e277c(player);
 }
 data_ov002_022cd238.phase++;
 }
 return 0;
 }
 return 1;
}



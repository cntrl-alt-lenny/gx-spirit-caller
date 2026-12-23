#include "../game/ov002_selection.h"

struct Phase { u32 phase:8, rest:24; };
struct Card { u32 id:13, flag:1, pad:8, value:8, rest:2; u8 pad4[16]; };
struct Player { u8 pad[48]; struct Card cards[16]; u8 tail[1784]; };
struct Packed { u32 value:9, player:1, slot:4, zero:1, one:1, clear:1, flag:1, mode:2, rest:12; };
struct Command { u32 card:16, slot:5, kind:2, pad:5, flag:1, pad2:2, player:1; };
extern struct Phase data_ov002_022cd238;
extern int data_ov002_022cd664[];
extern u8 data_ov002_022d008c[];
extern u8 data_ov002_022cf090[];
extern struct Player data_ov002_022cf08c[];
struct Entry { u16 id:13, rest:3; u16 pad; };
extern struct Entry data_ov002_022d0170[];
extern u8 data_ov002_022ce1a8[];
extern int func_0202e2a4(int unused0);
extern void func_ov002_021ae558(int p, unsigned int b, unsigned int c);
extern int func_ov002_021b939c(int index);
extern int func_ov002_021bac78(int player,int slot);
extern int func_ov002_021c8390(int a,int b);
extern int func_ov002_021c83ac(int a,int b);
extern int func_ov002_021c9d10(int arg);
extern void func_ov002_021d46ac(u16 a0,u16 a1,u16 a2,u16 a3);
extern int func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021d8fd0(int flag,int arg1,int arg2);
extern void func_ov002_021e267c(int player,int a,int b,int c);
extern int func_ov002_021e2fc4(int arg0,int arg1,int arg2);
extern int func_ov002_021fe2e4(void);
extern void func_ov002_0226af1c(int p,int q,int b,int c);
extern int func_ov002_022861bc(int a,int b,int c,int d,int arg5,int arg6);
static inline u32 encode(u32 player, u32 position, u32 active, u32 kind, u32 slot) {
 return (player & 1) | ((position & 31)<<1) | (active<<6) | ((kind & 1)<<14) | ((slot & 1)<<15);
}
int func_ov002_02278690(void) {
 Ov002Selection *s = &data_ov002_022cd220;
 u16 extra;
 int send;
 struct Packed packed;
 u32 command;
 switch (s->phase) {
 case 0:
  if (s->mode == 2) {
   if (func_ov002_021c9d10(s->player) == 0) s->mode = 0;
   else {
    if (data_ov002_022cd664[s->player] == 1) {
     *(int *)(data_ov002_022d008c+0xd44) = func_ov002_022861bc(s->player,s->card,s->active,s->count,(int)s->list,1);
    } else {
     if ((s->index >> 1) == 0) {
      s->index = s->player + (*(u32 *)(data_ov002_022cf090+(s->player & 1)*0x868) << 1);
      data_ov002_022d0170[s->index].id = (u16)s->card;
     }
     func_ov002_021ae558(0xf7,s->index,s->active);
    }
   }
  }
  data_ov002_022cd238.phase++;
  return 0;
 case 1:
  if (s->mode == 2) {
   s->mode = *(int *)(data_ov002_022d008c+0xd44);
   if (!s->mode) s->active = 1;
  }
  if (s->active) {
   u32 code = (((data_ov002_022cd220.flags & 0x10)>0) ^ s->player) ? 0x8000 : 0;
   code |= 0x60;
   func_ov002_021d46ac((u16)code,(u16)s->card,(u16)s->mode,(u16)((s->flags & 1 ? 1:0)+5));
  }
  switch(s->card) { case 0x14d5: if (data_ov002_022cd220.flags & 0x20) func_ov002_0226af1c(s->player,0xffff,1,1); break; }
  data_ov002_022cd238.phase++;
  return 0;
 case 2:
  if (func_0202e2a4(s->card)) {
   func_ov002_021d46ac((u16)((s->player?0x8000:0)|0x48),(u16)((u8)(s->active|(s->mode<<1)|(s->slot<<4))<<8),(u16)s->card,0);
  } else {
   extra=0;
   if (s->card == 0x1578) func_ov002_021e267c(s->player,(u16)s->card,1,0);
   if (s->flags & 1) {
    switch (s->card) {
    case 0x1472: case 0x1636: case 0x172f: case 0x1809: case 0x1aca:
     extra=(u16)func_ov002_021b939c(s->index); break;
    case 0x18fb:
     { int value=*(int *)(data_ov002_022ce1a8+0x6a8); if (value>0xffff) value=0xffff; extra=(u16)value; } break;
    case 0x1a4e: extra=(u16)*(int *)(data_ov002_022ce1a8+0x6a4); break;
    }
   }
   {
    func_ov002_021d46ac(0x2d,encode(s->player,s->slot,(s->flags & 1)>0,s->active,s->mode),(u16)s->index,extra);
   }
  }
  s = &data_ov002_022cd220;
  s->phase=8;
  return 0;
 case 8:
  {
   if (!data_ov002_022cf08c[s->player & 1].cards[s->slot].id) return 1;
   func_ov002_021d46ac((u16)((s->player?0x8000:0)|0x45),(u16)s->slot,data_ov002_022cd220.flags,s->count);
  }
  data_ov002_022cd238.phase++;
  return 0;
 case 9:
  if (func_ov002_021fe2e4()) return 0;
  switch ((int)s->savedCard) {
  case 0x12ea: case 0x17d5: case 0x1a2b: case 0x1a2c: case 0x1a2d: case 0x1a2e:
   func_ov002_021d58dc(s->player,s->slot,s->savedCard,5,0); break;
  case 0x14a7: case 0x14f7: case 0x188f: case 0x196b: case 0x196c: case 0x196d: case 0x196e: case 0x1990: case 0x1a5c:
   func_ov002_021d58dc(s->player,s->slot,s->savedCard,3,0); break;
  case 0x19f7: case 0x19f8:
   if (data_ov002_022cd220.flags & 0x20) func_ov002_021d58dc(s->player,s->slot,s->savedCard,3,0); break;
  case 0x151e:
   func_ov002_021d58dc(s->player,s->slot,s->savedCard,1,1); break;
  case 0x1481: case 0x156a: case 0x15ed: case 0x1619: case 0x16a4: case 0x17be: case 0x1876: case 0x1900: case 0x1944: case 0x1a7b: case 0x1af4: case 0x1af5: case 0x1b27:
   func_ov002_021d58dc(s->player,s->slot,s->savedCard,2,0); break;
  case 0x17d1: case 0x1822: case 0x185e: case 0x1ad6: case 0x1ad7: case 0x1adc: case 0x1add:
   func_ov002_021d58dc(s->player,s->slot,(u16)s->card,3,0); break;
  case 0x1595: func_ov002_021d8fd0(s->player,s->slot,1-s->player); break;
  case 0x19d2: func_ov002_021d8fd0(s->player,s->slot,1); break;
  case 0x18fe:
   func_ov002_021d58dc(s->player,s->slot,s->savedCard,3,0);
   func_ov002_021e267c(s->player,s->savedCard,1,(u16)func_ov002_021c83ac(s->player,s->slot)); break;
  case 0x1a31:
   { int value=func_ov002_021c8390(s->player,s->slot)/2;
    if (value>0xffff) value=0xffff;
    func_ov002_021d58dc(s->player,s->slot,s->savedCard,2,(u16)value);
   } break;
  case 0x1a65:
   func_ov002_021d58dc(s->player,s->slot,s->savedCard,(u16)((u8)((*(int *)(data_ov002_022d008c+0xcec)!=s->player)+1)<<4|2),0); break;
  }
  if (func_ov002_021bac78(s->player,s->slot)) {
   send=0;
   switch(s->card) {
   case 0x12b1: case 0x1388: case 0x14fc: case 0x164a: case 0x167c: case 0x16f8: case 0x16fb: case 0x1745: case 0x1788: case 0x17c9: case 0x17ee: case 0x1807: case 0x180b: case 0x180c: case 0x1996: case 0x19a7: case 0x19f4: case 0x1a80: case 0x1ab1:
    send=1; break;
   case 0x16f7: if (data_ov002_022cd220.flags&0x20) send=1; break;
   case 0x176c: case 0x185c: case 0x197d: case 0x1a28: case 0x1a92:
    send=(s->savedCard==s->card); break;
   case 0x190a: send=(s->savedCard==s->card && !(data_ov002_022cd220.flags&0x20)); break;
   case 0x19ef: case 0x1a4e: send=(data_ov002_022cd220.flags&1)!=0; break;
   case 0x1a05: if (s->savedCard==0x1a0c) send=1; break;
   }
   if (send) {
    packed.player=s->player;
    packed.slot=s->slot;
    packed.one=1;
    packed.zero=s->mode;
    packed.value=data_ov002_022cf08c[s->player & 1].cards[s->slot].flag + data_ov002_022cf08c[s->player & 1].cards[s->slot].value * 2;
    packed.clear=0;
    packed.flag=(data_ov002_022cd220.flags&1)>0;
    packed.mode=s->distinct;
    command = ((s->player << 31) & 0x80000000) | 0x10200000 | ((s->slot<<16)&0x1f0000) | (u16)s->card;
    func_ov002_021e2fc4(command,(u16)packed.value,*(int *)&packed);
   }
  }
  data_ov002_022cd238.phase++;
  return 0;
 default: return 1;
 }
}

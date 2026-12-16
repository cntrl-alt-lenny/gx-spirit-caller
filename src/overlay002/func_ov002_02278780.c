typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct State {
 u32 player:1, position:4, kind:1, slot:2, card:15, index:9;
 u16 flags; u16 effect;
 u8 arg, mode;
 u8 pad[6];
 int out; int pad20;
 u32 phase:8, rest:24;
};
struct Phase { u32 phase:8, rest:24; };
struct Card { u32 id:13, flag:1, pad:8, value:8, rest:2; u8 pad4[16]; };
struct Player { u8 pad[48]; struct Card cards[16]; u8 tail[1784]; };
struct Packed { u32 value:9, player:1, slot:4, zero:1, one:1, clear:1, flag:1, mode:2, rest:12; };
struct Command { u32 card:16, slot:5, kind:2, pad:5, flag:1, pad2:2, player:1; };
extern struct State data_ov002_022cd300;
extern struct Phase data_ov002_022cd318;
extern int data_ov002_022cd744[];
extern u8 data_ov002_022d016c[];
extern u8 data_ov002_022cf170[];
extern struct Player data_ov002_022cf16c[];
struct Entry { u16 id:13, rest:3; u16 pad; };
extern struct Entry data_ov002_022d0250[];
extern u8 data_ov002_022ce288[];
extern int func_0202e2f8(int unused0);
extern void func_ov002_021ae638(int p, unsigned int b, unsigned int c);
extern int func_ov002_021b947c(int index);
extern int func_ov002_021bad58(int player,int slot);
extern int func_ov002_021c8470(int a,int b);
extern int func_ov002_021c848c(int a,int b);
extern int func_ov002_021c9df0(int arg);
extern void func_ov002_021d479c(u16 a0,u16 a1,u16 a2,u16 a3);
extern int func_ov002_021d59cc(int arg0,int arg1,int arg2,int arg3,u16 arg4);
extern int func_ov002_021d90c0(int flag,int arg1,int arg2);
/* The existing wrapper types the numeric player selector as void *; this caller passes a numeric bitfield. */
extern void func_ov002_021e276c(void *self,int a,int b,int c);
extern int func_ov002_021e30b4(int arg0,int arg1,int arg2);
extern int func_ov002_021fe3d4(void);
extern void func_ov002_0226b00c(int p,int q,int b,int c);
extern int func_ov002_022862cc(int a,int b,int c,int d,int arg5,int arg6);
static inline u32 encode(u32 player, u32 position, u32 active, u32 kind, u32 slot) {
 return (player & 1) | ((position & 31)<<1) | (active<<6) | ((kind & 1)<<14) | ((slot & 1)<<15);
}
int func_ov002_02278780(void) {
 struct State *s = &data_ov002_022cd300;
 u16 extra;
 int send;
 struct Packed packed;
 u32 command;
 switch (s->phase) {
 case 0:
  if (s->slot == 2) {
   if (func_ov002_021c9df0(s->player) == 0) s->slot = 0;
   else {
    if (data_ov002_022cd744[s->player] == 1) {
     *(int *)(data_ov002_022d016c+0xd44) = func_ov002_022862cc(s->player,s->card,s->kind,s->arg,(int)&s->out,1);
    } else {
     if ((s->index >> 1) == 0) {
      s->index = s->player + (*(u32 *)(data_ov002_022cf170+(s->player & 1)*0x868) << 1);
      data_ov002_022d0250[s->index].id = (u16)s->card;
     }
     func_ov002_021ae638(0xf7,s->index,s->kind);
    }
   }
  }
  data_ov002_022cd318.phase++;
  return 0;
 case 1:
  if (s->slot == 2) {
   s->slot = *(int *)(data_ov002_022d016c+0xd44);
   if (!s->slot) s->kind = 1;
  }
  if (s->kind) {
   u32 code = (((data_ov002_022cd300.flags & 0x10)>0) ^ s->player) ? 0x8000 : 0;
   code |= 0x60;
   func_ov002_021d479c((u16)code,(u16)s->card,(u16)s->slot,(u16)((s->flags & 1 ? 1:0)+5));
  }
  switch(s->card) { case 0x14d5: if (data_ov002_022cd300.flags & 0x20) func_ov002_0226b00c(s->player,0xffff,1,1); break; }
  data_ov002_022cd318.phase++;
  return 0;
 case 2:
  if (func_0202e2f8(s->card)) {
   func_ov002_021d479c((u16)((s->player?0x8000:0)|0x48),(u16)((u8)(s->kind|(s->slot<<1)|(s->position<<4))<<8),(u16)s->card,0);
  } else {
   extra=0;
   if (s->card == 0x1578) func_ov002_021e276c(s->player,(u16)s->card,1,0);
   if (s->flags & 1) {
    switch (s->card) {
    case 0x1472: case 0x1636: case 0x172f: case 0x1809: case 0x1aca:
     extra=(u16)func_ov002_021b947c(s->index); break;
    case 0x18fb:
     { int value=*(int *)(data_ov002_022ce288+0x6a8); if (value>0xffff) value=0xffff; extra=(u16)value; } break;
    case 0x1a4e: extra=(u16)*(int *)(data_ov002_022ce288+0x6a4); break;
    }
   }
   {
    func_ov002_021d479c(0x2d,encode(s->player,s->position,(s->flags & 1)>0,s->kind,s->slot),(u16)s->index,extra);
   }
  }
  s = &data_ov002_022cd300;
  s->phase=8;
  return 0;
 case 8:
  {
   if (!data_ov002_022cf16c[s->player & 1].cards[s->position].id) return 1;
   func_ov002_021d479c((u16)((s->player?0x8000:0)|0x45),(u16)s->position,data_ov002_022cd300.flags,s->arg);
  }
  data_ov002_022cd318.phase++;
  return 0;
 case 9:
  if (func_ov002_021fe3d4()) return 0;
  switch ((int)s->effect) {
  case 0x12ea: case 0x17d5: case 0x1a2b: case 0x1a2c: case 0x1a2d: case 0x1a2e:
   func_ov002_021d59cc(s->player,s->position,s->effect,5,0); break;
  case 0x14a7: case 0x14f7: case 0x188f: case 0x196b: case 0x196c: case 0x196d: case 0x196e: case 0x1990: case 0x1a5c:
   func_ov002_021d59cc(s->player,s->position,s->effect,3,0); break;
  case 0x19f7: case 0x19f8:
   if (data_ov002_022cd300.flags & 0x20) func_ov002_021d59cc(s->player,s->position,s->effect,3,0); break;
  case 0x151e:
   func_ov002_021d59cc(s->player,s->position,s->effect,1,1); break;
  case 0x1481: case 0x156a: case 0x15ed: case 0x1619: case 0x16a4: case 0x17be: case 0x1876: case 0x1900: case 0x1944: case 0x1a7b: case 0x1af4: case 0x1af5: case 0x1b27:
   func_ov002_021d59cc(s->player,s->position,s->effect,2,0); break;
  case 0x17d1: case 0x1822: case 0x185e: case 0x1ad6: case 0x1ad7: case 0x1adc: case 0x1add:
   func_ov002_021d59cc(s->player,s->position,(u16)s->card,3,0); break;
  case 0x1595: func_ov002_021d90c0(s->player,s->position,1-s->player); break;
  case 0x19d2: func_ov002_021d90c0(s->player,s->position,1); break;
  case 0x18fe:
   func_ov002_021d59cc(s->player,s->position,s->effect,3,0);
   func_ov002_021e276c(s->player,s->effect,1,(u16)func_ov002_021c848c(s->player,s->position)); break;
  case 0x1a31:
   { int value=func_ov002_021c8470(s->player,s->position)/2;
    if (value>0xffff) value=0xffff;
    func_ov002_021d59cc(s->player,s->position,s->effect,2,(u16)value);
   } break;
  case 0x1a65:
   func_ov002_021d59cc(s->player,s->position,s->effect,(u16)((u8)((*(int *)(data_ov002_022d016c+0xcec)!=s->player)+1)<<4|2),0); break;
  }
  if (func_ov002_021bad58(s->player,s->position)) {
   send=0;
   switch(s->card) {
   case 0x12b1: case 0x1388: case 0x14fc: case 0x164a: case 0x167c: case 0x16f8: case 0x16fb: case 0x1745: case 0x1788: case 0x17c9: case 0x17ee: case 0x1807: case 0x180b: case 0x180c: case 0x1996: case 0x19a7: case 0x19f4: case 0x1a80: case 0x1ab1:
    send=1; break;
   case 0x16f7: if (data_ov002_022cd300.flags&0x20) send=1; break;
   case 0x176c: case 0x185c: case 0x197d: case 0x1a28: case 0x1a92:
    send=(s->effect==s->card); break;
   case 0x190a: send=(s->effect==s->card && !(data_ov002_022cd300.flags&0x20)); break;
   case 0x19ef: case 0x1a4e: send=(data_ov002_022cd300.flags&1)!=0; break;
   case 0x1a05: if (s->effect==0x1a0c) send=1; break;
   }
   if (send) {
    packed.player=s->player;
    packed.slot=s->position;
    packed.one=1;
    packed.zero=s->slot;
    packed.value=data_ov002_022cf16c[s->player & 1].cards[s->position].flag + data_ov002_022cf16c[s->player & 1].cards[s->position].value * 2;
    packed.clear=0;
    packed.flag=(data_ov002_022cd300.flags&1)>0;
    packed.mode=s->mode;
    command = ((s->player << 31) & 0x80000000) | 0x10200000 | ((s->position<<16)&0x1f0000) | (u16)s->card;
    func_ov002_021e30b4(command,(u16)packed.value,*(int *)&packed);
   }
  }
  data_ov002_022cd318.phase++;
  return 0;
 default: return 1;
 }
}

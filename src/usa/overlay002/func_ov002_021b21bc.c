#include "../game/ov002_duel.h"

typedef struct { u32 pad:13; u32 bit:1; u32 pad2:8; u32 index:8; u32 pad3:2; } Input;

extern void func_ov002_021b2108(int idx, int arg1, int arg2, int arg3);
extern void func_ov002_021b204c(int idx, int val, int flag);
extern void func_ov002_021b1ca4(int index);
void func_ov002_021b21bc(Input *input)
{
 int who = input->index * 2 + input->bit;
 int side, i, idx, next;
 Ov002Node *n;
 for (side=0; side<2; side++) {
  for (i=5;i<=10;i++) {
   u32 active=data_ov002_022cf08c.players[side & 1].slots[i].active;
   if (active!=0) {
    int id=data_ov002_022cf08c.players[side & 1].slots[i].card.id;
    switch (id) {
    case 0x1368:
     { u32 flags=data_ov002_022cf08c.players[side & 1].slots[i].flags;
       active &= ~((flags>>6)&1);
       if (active & ~(((flags>>1)|(flags>>2))&1))
        func_ov002_021b2108(data_ov002_022cf08c.players[side & 1].slots[i].chain,(u16)id,who,1);
     } break;
    case 0x159c:
     func_ov002_021b2108(data_ov002_022cf08c.players[side & 1].slots[i].chain,(u16)id,who,1); break;
    case 0x1668:
     idx=data_ov002_022cf08c.players[side & 1].slots[i].chain;
     while(idx!=0) {
      n=&data_ov002_022cf08c.nodes[idx];
      next=n->next;
      if (n->pair==id && n->kind==3 && who==((u32)n->value>>3)) n->value=0;
      idx=next;
     } break;
    }
   }
  }
 }
 for(side=0;side<2;side++) {
  idx=data_ov002_022cf08c.players[side & 1].slots[11].chain;
  while(idx!=0) {
   n=&data_ov002_022cf08c.nodes[idx];
   next=n->next;
   if(n->kind<6) {
    int current=input->index*2+input->bit;
    if(n->value==current) {
     switch(n->pair) {
     case 0x12c8: case 0x13a6: case 0x1466: case 0x1522:
     case 0x156b: case 0x1571: case 0x17de: case 0x1811:
     case 0x185c: case 0x18bc: case 0x197f: case 0x19f7:
     case 0x19f8: case 0x1a61: case 0x1a62: case 0x1a64: case 0x1a9f:
      func_ov002_021b1ca4(idx); break;
     }
    } else if(current==((u32)n->value>>3)) {
     switch(n->pair) {
     case 0x140c: case 0x15b8: case 0x16b9: case 0x1a02: case 0x1a7a:
      func_ov002_021b1ca4(idx); break;
     }
    }
   }
   idx=next;
  }
 }
 func_ov002_021b204c(data_ov002_022cf08c.records[who].unk2,0x18d9,1);
}

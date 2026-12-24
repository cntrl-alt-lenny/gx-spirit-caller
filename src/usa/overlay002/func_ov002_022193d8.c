typedef unsigned short u16;
typedef unsigned char u8;
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { char pad[6]; struct { u16 lo:8; u16 hi:8; } count; struct Slot slots[5]; u16 start; };
typedef struct { u16 id; u16 side:1; u16 kind:5; u16 rest:10; } Card;
typedef struct { u16 id; u16 side:1; u16 rest:15; u16 pad:2; u16 flag:1; u16 rest4:13; u16 f6; u16 f8; u16 value; } Obj;
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;
extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int x);
extern int Card_GetFlipKind(int id);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int func_ov002_021c1fa4(Card *card, int side, int slot, int check);
extern int Ov002_RemoveSlotFromPlay(int a, int b, int c, int unused3);
extern void Ov002_QueueRemoveFromPlayByDeckId(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_QueueWait(int arg0);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void func_ov002_0226af64(int arg0);
int func_ov002_022193d8(Obj *self) {
 int packed;
 int side, slot, id;
 if (self->flag) return 0;
 switch (data_ov002_022ce1a8.state) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)self, 0, &packed) == 0) return 0;
  side = (u8)packed;
  slot = (u8)((u16)packed >> 8);
  if (func_ov002_02257564((int)self, side, slot) == 0) return 0;
  if (func_ov002_021c1fa4((Card *)self, side, slot, 1) == 0) return 0;
  self->value = Ov002_GetSlotCardId(side, slot);
  id = self->value;
  if (Ov002_RemoveSlotFromPlay((int)self, side, slot, 2) == 0) return 0;
  Ov002_QueueWait(30);
  switch (self->id) {
  case 0x1363:
   if (Card_IsMonster(id) != 0) {
    if (Card_GetFlipKind(id) == 1) return 0x7f;
   }
   return 0;
  case 0x1364:
   if (Card_GetType(id) == 0x17) return 0x7f;
   return 0;
  }
  return 0;
 case 0x7f:
  Ov002_QueueRemoveFromPlayByDeckId(self->side, self->value, 1, 0);
  return 0x7e;
 case 0x7e:
  Ov002_QueueRemoveFromPlayByDeckId(1-self->side, self->value, 1, 1);
  return 0x7d;
 case 0x7d:
  func_ov002_0226af64(self->side);
  return 0x7c;
 case 0x7c:
  func_ov002_0226af64(1-self->side);
  return 0x7b;
 case 0x7b:
  Ov002_QueueDeckShuffle(self->side);
  return 0x7a;
 case 0x7a:
  Ov002_QueueDeckShuffle(1-self->side);
  return 1;
 }
 return 0;
}

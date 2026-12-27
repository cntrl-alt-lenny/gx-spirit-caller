typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
struct Self { u16 id; u16 side:1; u16 rest:15; u16 pad[3]; u16 card; u16 cards[2]; u16 count; };
struct node;
struct Node;
struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 rest:2; };
extern struct { char pad[0x5a8]; int state, side, index; } data_ov002_022ce288;
extern struct { char pad[0xd94]; u32 cur; } data_ov002_022d016c;
extern struct { char pad[0xb0]; u16 value; } data_ov002_022d0e6c;
extern char data_ov002_022cf1a4[];
extern struct Record data_ov002_022cdc88[];
extern int Card_GetDeckLimit(int id);
extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int func_02030808(int a);
extern int Ov002_FindCard(u32 copy);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountOwnedOnFieldAndInGrave(int player, int id);
extern int Ov002_CountFreeMonsterZones(int a);
extern int Ov002_CanSpecialSummon(int a);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern void func_ov002_021d873c(int player, int area);
extern void func_ov002_021e16a4(int player, int id, int all, int flag);
extern void Ov002_QueueSetHandOpen(int player, int open);
extern void Ov002_QueueDeckShuffle(int player);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern u16 Ov002_GetTargetSlot(struct node *a, int b);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_ListCards(int player, int card, int filter);
extern void Ov002_RequestChooseEffectTarget(int player, int effectId, int value);
extern void func_ov002_0226b054(int player);

extern void Ov002_RequestCardPromptWithValue(int player, int effectId, int value);
extern int Ov002_FilterInfernoRecklessSummonMonster(u32 player, int area, int index);
extern void func_ov002_0227ac64(int player, struct Record *card, int faceUp, int position,
        u32 sourceAndFlags);
int Ov002_ResolveInfernoRecklessSummon(struct Self *self) {
 int n = data_ov002_022ce288.side;
 int player = n ^ self->side;
 switch (data_ov002_022ce288.state) {
 case 0x80:
  self->cards[0] = 0;
  self->cards[1] = 0;
  if (Ov002_CanSpecialSummon(1-self->side) && Ov002_CountFreeMonsterZones(1-self->side)) {
   int i;
   data_ov002_022d016c.cur = 1-self->side;
   for (i=0;i<=4;i++) {
    if (Ov002_FilterInfernoRecklessSummonMonster(1-self->side,i,0)) {
     Ov002_RequestChooseEffectTarget(1-self->side,self->id,0);
     return 0x7f;
    }
   }
  }
  return 0x7e;
 case 0x7f:
  func_ov002_021d873c((u8)data_ov002_022d0e6c.value,(u8)(data_ov002_022d0e6c.value>>8));
  self->cards[1] = Ov002_GetSlotCardId((u8)data_ov002_022d0e6c.value,(u8)(data_ov002_022d0e6c.value>>8));
  return 0x7e;
 case 0x7e:
  if (Ov002_CanSpecialSummon(self->side) && Ov002_CountFreeMonsterZones(self->side) && Ov002_IsTargetStillThere((struct Node *)self,0,0)) {
   int v = Ov002_GetTargetSlot((struct node *)self,0);
   int a = (u8)v;
   int b = (u8)((u16)v >> 8);
   int id = Ov002_GetSlotCardId(a,b);
   if (*(u16 *)(data_ov002_022cf1a4+(a&1)*0x868+(short)b*0x14) && Card_IsMonster(id) && func_02030808(id))
    self->cards[0] = Ov002_GetSlotCardId(a,b);
  }
  func_ov002_021e2b3c();
  data_ov002_022ce288.side = 0;
  return 0x7d;
 case 0x7d:
  self->card = self->cards[n];
  if (!self->card) return 0x64;
  self->count = Ov002_ListCards(player,self->id,self->card);
  data_ov002_022ce288.index = 0;
  if (!self->count) {
   Ov002_RequestCardPromptWithValue(player,self->id,0);
   return 0x78;
  }
  if (Ov002_CountFreeMonsterZones(player) >= self->count) return 0x7c;
  Ov002_RequestCardPromptWithValue(player,self->id,1);
  return 0x7a;
 case 0x7c:
  if (data_ov002_022ce288.index < self->count) {
   struct Record *p = &data_ov002_022cdc88[data_ov002_022ce288.index];
   int mode = player!=self->side?2:0;
   func_ov002_0227ac64(player,p,1,mode,0);
   data_ov002_022ce288.index++;
   return 0x7c;
  }
  return 0x78;
 case 0x7a:
  if (data_ov002_022ce288.index < self->count) {
   struct Record *p = &data_ov002_022cdc88[data_ov002_022ce288.index];
   if ((u8)((u16)Ov002_FindCard(p->value*2+p->bit)>>8)==11)
    Ov002_SendHandCardToGrave(player,p,0);
   data_ov002_022ce288.index++;
   return 0x7a;
  }
  func_ov002_021e16a4(player,self->card,1,player!=self->side?1:0);
  return 0x78;
 case 0x78:
  {
   int num = Ov002_CountOwnedOnFieldAndInGrave(player,self->card);
   if (num >= Card_GetDeckLimit(self->card)) return 0x75;
   if (Card_IsSpecialSummonOnly(self->card)) return 0x75;
   Ov002_QueueSetHandOpen(player,1);
   return 0x77;
  }
 case 0x77:
  func_ov002_0226b054(1-player);
  return 0x76;
 case 0x76:
  Ov002_QueueSetHandOpen(player,0);
  return 0x75;
 case 0x75:
  Ov002_QueueDeckShuffle(player);
  return 0x64;
 case 0x64:
  if (++data_ov002_022ce288.side < 2) return 0x7d;
  func_ov002_021e2c5c();
  return 0;
 }
 return 0;
}



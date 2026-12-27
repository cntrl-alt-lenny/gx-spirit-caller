#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 row:5; u16 rest:10; u16 pad4:6; u16 value:9; u16 pad5:1; u16 pad6; u16 slots[2]; u16 key; u16 saved; };
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
struct State { char pad[0x5a8]; int step; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_CanActivateEffect(void *effect, void *context);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_AiPickTarget(int player, int policy, int (*filter)(int,int,int));
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void func_ov002_02259204(int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AskForCardPosition(int text, unsigned int copy, unsigned int faceUp);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern void *Ov002_GetCardWordByCopy(int copy);
extern void func_ov002_0227ab74(int player, Ov002CardWord *card, int faceUp, int position,
        u32 sourceAndFlags);
extern int Ov002_GetSlotAttack(int a, int b);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
int Ov002_ResolveCommonSoul(struct Self *self, void *arg) {
 int packed = Ov002_GetTargetSlot((struct node *)self, 0);
 int player = packed & 0xff;
 int row = ((int)(u16)packed >> 8) & 0xff;
 switch (data_ov002_022ce1a8.step) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)self,0,0) != 0 && Ov002_EffectStillFitsSlot((int)self,player,row) != 0 && Ov002_CanActivateEffect(self,arg) != 0) {
   Ov002_ShowPrompt(self->player,MSG_SUMMON_FROM_HAND);
   return 0x7f;
  }
  return 0;
 case 0x7f:
  if (data_ov002_022cd664[self->player] == 1) Ov002_AiPickTarget(self->player,self->id,Ov002_GetOwnListableHandAction);
  else func_ov002_02259204((int)Ov002_GetOwnListableHandAction);
  return 0x7e;
 case 0x7e:
  if (Ov002_IsTargetPicked() != 0) {
   Ov002CardWord *entry = data_ov002_022cf08c.players[data_ov002_022cf08c.selectedPlayer & 1].hand;
   self->key = entry[data_ov002_022cf08c.selectedIndex].index * 2 + entry[data_ov002_022cf08c.selectedIndex].player;
   if (data_ov002_022cd664[self->player] == 1) data_ov002_022cf08c.dialogResult = 0;
   else Ov002_AskForCardPosition(0xf7,self->key,1);
   return 0x7d;
  }
  return 0x80;
 case 0x7d: {
  int flags;
  self->saved = Ov002_FindFreeMonsterZone(player);
  flags = 0;
  if (player != self->player) flags = 0x10;
  func_ov002_0227ab74(player,Ov002_GetCardWordByCopy(self->key),1,data_ov002_022cf08c.dialogResult,(u16)flags | ((u32)self->id << 16));
  return 0x7c;
 }
 case 0x7c: {
  int amount = Ov002_GetSlotAttack(player,self->saved);
  if (amount > 0xffff) amount = 0xffff;
  Ov002_QueueAddSlotEffect(player,row,(u16)((u8)self->player | ((u8)self->row << 8)),0x17,(u16)amount);
  Ov002_QueueAddSlotEffect(player,self->saved,(u16)((u8)self->player | ((u8)self->row << 8)),7,0);
  Ov002_QueueAddSlotEffect(player,self->saved,self->id,3,self->value);
  return 0;
 }
 }
 return 0;
}

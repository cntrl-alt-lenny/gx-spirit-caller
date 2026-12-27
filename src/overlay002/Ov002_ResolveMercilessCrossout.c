typedef unsigned short u16;
typedef unsigned char u8;
struct Node;
struct node;
struct Self { u16 id; u16 side:1; u16 rest:15; };
struct Global { char pad[0x5a8]; int state; };
extern struct Global data_ov002_022ce288;
extern char data_ov002_022cf178[];
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_SendSlotToGrave(int a, int b, int c);
extern void Ov002_RequestMercilessCrossoutHandSend(int player, int opposingEffect, int count);
int Ov002_ResolveMercilessCrossout(struct Self *self) {
 int ret, x, y;
 int side;
 switch (data_ov002_022ce288.state) {
 case 0x80:
  if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
   ret = Ov002_GetTargetSlot((struct node *)self, 0);
   x = (u8)ret;
   y = (u8)((u16)ret >> 8);
   if (Ov002_EffectStillFitsSlot((int)self, x, y)) {
    Ov002_SendSlotToGrave((int)self, x, y);
    return 0x7f;
   }
  }
  return 0;
 case 0x7f:
  side = 1 - self->side;
  if (*(int *)(data_ov002_022cf178 + (side & 1) * 0x868))
   Ov002_RequestMercilessCrossoutHandSend(side, 1, 1);
  return 0;
 }
 return 0;
}

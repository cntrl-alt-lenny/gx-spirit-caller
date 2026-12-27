typedef unsigned short u16;
struct Ov002Self { u16 a; };
struct Node;
struct node;
extern int gOv002_Battle[];
extern int Ov002_RunCanActivateTest(void *effect, int context);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_GetSlotAttack(int a, int b);
extern int func_ov002_021d5918(struct Ov002Self *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);
int Ov002_ResolveCoveringFire(struct Ov002Self *self, int arg1) {
 int side = gOv002_Battle[1];
 int slot = gOv002_Battle[8];
 int packed, a, b;
 if (Ov002_RunCanActivateTest(self, arg1) == 0) return 0;
 if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
  packed = Ov002_GetTargetSlot((struct node *)self, 0);
  a = packed & 0xff;
  b = ((u16)packed >> 8) & 0xff;
  if (Ov002_EffectStillFitsSlot((int)self, a, b) != 0) {
   func_ov002_021d5918(self, side, slot, self->a, 4, (u16)Ov002_GetSlotAttack(a, b));
  }
 }
 return 0;
}

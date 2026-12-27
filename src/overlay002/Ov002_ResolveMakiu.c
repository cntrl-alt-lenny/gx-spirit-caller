typedef unsigned short u16;
typedef unsigned int u32;
struct Card { u16 id; u16 side:1; u16 pad:5; u16 kind:6; u16 rest:4; };
struct Row { u32 id:13; u32 rest:19; char pad[4]; u16 value; char tail[10]; };
extern char data_ov002_022cf16c[];
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_GetSlotDefense(int a, int b);
extern int Ov002_DestroySlots(int a, int b);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern int Ov002_IsTargetStillThere(struct Card *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
int Ov002_ResolveMakiu(struct Card *self) {
 int packed;
 int side, slot, value, i, mask;
 struct Row *row;
 char *base;
 int bit, other;
 if (self->kind != 0x23) Ov002_AddPlayerEffect(self->side, self->id, 1, 0);
 if (Ov002_IsTargetStillThere(self, 0, &packed)) {
  side = (unsigned char)packed;
  slot = (unsigned char)((u16)packed >> 8);
  if (Ov002_EffectStillFitsSlot((int)self, side, slot)) {
   value = Ov002_GetSlotAttack(side, slot);
   other = 1 - side;
   base = data_ov002_022cf16c + (other & 1) * 0x868;
   mask = 0;
   for (i = 0, row = (struct Row *)(base + 0x30), bit = other * 16; i < 5; i++, row++, base += 20, bit++) {
    if (row->id && *(u16 *)(base + 0x38)) {
     if (Ov002_GetSlotDefense(other, i) <= value) mask |= 1 << bit;
    }
   }
   Ov002_DestroySlots((int)self, mask);
  }
 }
 return 0;
}





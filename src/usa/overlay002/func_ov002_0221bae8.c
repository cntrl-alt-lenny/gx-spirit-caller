typedef unsigned short u16;
typedef unsigned char u8;
struct node { u16 kind; u16 owner:1; u16 rest:15; u16 pad4; u16 count; u16 arr8[5]; u16 f18; };
struct Node;
struct State { char pad[0x5a8]; int state; int slot; };
extern struct State data_ov002_022ce1a8;
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern void func_ov002_021ae320(int, int);
extern int Ov002_CountInDeck(int, int);
extern int Ov002_FindFreeSpellZone(int);
extern int Ov002_HasSpellZoneForCard(int, int);
extern void func_ov002_021d5c58(int, int, int);
extern void func_ov002_021e15b4(int, int, int, int);
extern int Ov002_PlaceDeckCardById(int, int, int);
extern void Ov002_QueueDeckShuffle(int);
extern int func_ov002_021e788c(struct node *, int, int);
extern int func_ov002_021fe2e4(void);
extern int Ov002_IsTargetStillThere(struct Node *, int, int *);
extern void func_ov002_0226af64(int);
int func_ov002_0221bae8(struct node *self) {
 int pair=Ov002_GetTargetSlot(self,0);
 switch(data_ov002_022ce1a8.state) {
 case 128:
  if (!Ov002_HasSpellZoneForCard(self->owner,0x13ea) || !Ov002_IsTargetStillThere((struct Node *)self,0,0) || !func_ov002_021e788c(self,(u8)pair,(u8)((u16)pair >> 8))) {
  if (Ov002_CountInDeck(self->owner,0x13ea)) {
   func_ov002_021e15b4(self->owner,0x13ea,0,0); return 1;
  } else { func_ov002_021ae320(self->owner,13); return 120; }
 } else { return 127; }
 case 127: {
  int slot=Ov002_FindFreeSpellZone(self->owner);
  data_ov002_022ce1a8.slot=slot;
  Ov002_PlaceDeckCardById(self->owner,0x13ea,slot);
  return 126;
 }
 case 126:
  func_ov002_021d5c58(self->owner, (u16)((u8)self->owner | ((u8)data_ov002_022ce1a8.slot << 8)), (u16)pair); return 125;
 case 125: func_ov002_021fe2e4(); return 1;
 case 120: func_ov002_0226af64(1-self->owner); return 1;
 case 1: Ov002_QueueDeckShuffle(self->owner); return 0;
 default: return 0;
 }
}


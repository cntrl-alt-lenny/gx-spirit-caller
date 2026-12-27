typedef unsigned short u16;
typedef unsigned char u8;
struct node { u16 id; u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 flip:1; u16 rest:1; u16 pad4; u16 count:8; u16 rest6:8; u16 arr8[5]; u16 f18; };
typedef struct { char _pad[6]; u16 field6:8; u16 pad6h:8; } S021b8ecc;
typedef struct { u16 id; u16 side:1; u16 rest:15; } Card;
extern int Ov002_TargetsOneMonsterSlot(S021b8ecc *p);
extern int Card_IsMonster(int id);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int func_ov002_021c1ef0(Card *card, int side, int slot);
extern int Ov002_IsAlternateEffectTarget(void *arg0, int player, int idx);
extern int gOv002_Battle[3];
int Ov002_CanActivateRedirectAttackOrEffect(struct node *self, struct node *other) {
 int i; int pair; u8 kind;
 if (other && Ov002_TargetsOneMonsterSlot((S021b8ecc *)other) &&
     self->owner != (other->owner ^ other->flip) &&
     !Card_IsMonster(other->id) &&
     (u8)Ov002_GetTargetSlot(other,0) == self->owner) {
  pair=Ov002_GetTargetSlot(other,0);
  kind=(u16)pair >> 8;
  if (kind <= 4) {
  for (i=0; i<5; i++) {
   if (func_ov002_021c1ef0((Card *)self,self->owner,i)) {
    if (Ov002_IsAlternateEffectTarget(other,self->owner,i)) return 2;
   }
  }
 }
 }
 if (self->category == 0x12 && gOv002_Battle[2] == 0 &&
     gOv002_Battle[0] != self->owner &&
     gOv002_Battle[1] == self->owner) return 1;
 return 0;
}


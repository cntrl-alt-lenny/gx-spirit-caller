typedef unsigned short u16;
typedef unsigned char u8;
struct node { u16 id; u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 flip:1; u16 rest:1; u16 pad4; u16 count:8; u16 rest6:8; u16 arr8[5]; u16 f18; };
typedef struct { char _pad[6]; u16 field6:8; u16 pad6h:8; } S021b8ecc;
typedef struct { u16 id; u16 side:1; u16 rest:15; } Card;
extern int func_ov002_021b8dec(S021b8ecc *p);
extern int func_0202e1e0(int x);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_021c1e10(Card *card, int side, int slot);
extern int func_ov002_022017dc(void *arg0, int player, int idx);
extern int data_ov002_022cd314[3];
int func_ov002_02202c6c(struct node *self, struct node *other) {
 int i; int pair; u8 kind;
 if (other && func_ov002_021b8dec((S021b8ecc *)other) &&
     self->owner != (other->owner ^ other->flip) &&
     !func_0202e1e0(other->id) &&
     (u8)func_ov002_0223dda4(other,0) == self->owner) {
  pair=func_ov002_0223dda4(other,0);
  kind=(u16)pair >> 8;
  if (kind <= 4) {
  for (i=0; i<5; i++) {
   if (func_ov002_021c1e10((Card *)self,self->owner,i)) {
    if (func_ov002_022017dc(other,self->owner,i)) return 2;
   }
  }
 }
 }
 if (self->category == 0x12 && data_ov002_022cd314[2] == 0 &&
     data_ov002_022cd314[0] != self->owner &&
     data_ov002_022cd314[1] == self->owner) return 1;
 return 0;
}


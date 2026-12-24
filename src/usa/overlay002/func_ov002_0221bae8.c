typedef unsigned short u16;
typedef unsigned char u8;
struct node { u16 kind; u16 owner:1; u16 rest:15; u16 pad4; u16 count; u16 arr8[5]; u16 f18; };
struct Node;
struct State { char pad[0x5a8]; int state; int slot; };
extern struct State data_ov002_022ce1a8;
extern u16 func_ov002_0223dda4(struct node *, int);
extern void func_ov002_021ae320(int, int);
extern int func_ov002_021ba5ec(int, int);
extern int func_ov002_021bcf50(int);
extern int func_ov002_021bd030(int, int);
extern void func_ov002_021d5c58(int, int, int, int);
extern void func_ov002_021e15b4(int, int, int, int);
extern int func_ov002_021e1a34(int, int, int);
extern int func_ov002_021e277c(int);
extern int func_ov002_021e788c(struct node *, int, int);
extern int func_ov002_021fe2e4(void);
extern int func_ov002_0223de48(struct Node *, int, int *);
extern void func_ov002_0226af64(int);
int func_ov002_0221bae8(struct node *self) {
 int pair=func_ov002_0223dda4(self,0);
 switch(data_ov002_022ce1a8.state) {
 case 128:
  if (!func_ov002_021bd030(self->owner,0x13ea) || !func_ov002_0223de48((struct Node *)self,0,0) || !func_ov002_021e788c(self,(u8)pair,(u8)((u16)pair >> 8))) {
  if (func_ov002_021ba5ec(self->owner,0x13ea)) {
   func_ov002_021e15b4(self->owner,0x13ea,0,0); return 1;
  } else { func_ov002_021ae320(self->owner,13); return 120; }
 } else { return 127; }
 case 127: {
  int slot=func_ov002_021bcf50(self->owner);
  data_ov002_022ce1a8.slot=slot;
  func_ov002_021e1a34(self->owner,0x13ea,slot);
  return 126;
 }
 case 126:
  func_ov002_021d5c58(self->owner,(u16)((u8)self->owner | ((u8)data_ov002_022ce1a8.slot << 8)),(u16)pair,(u8)self->owner); return 125;
 case 125: func_ov002_021fe2e4(); return 1;
 case 120: func_ov002_0226af64(1-self->owner); return 1;
 case 1: func_ov002_021e277c(self->owner); return 0;
 default: return 0;
 }
}


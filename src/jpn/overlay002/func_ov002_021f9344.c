typedef unsigned short u16;
struct Node {
 u16 kind;
 u16 owner:1; u16 slot:5; u16 category:6; u16 mode:2; u16 rest:2;
 u16 low:6; u16 index:9; u16 high:1;
};
struct Card { unsigned id:13; unsigned flag:1; unsigned rest:8; unsigned index:8; unsigned end:2; };
struct Entry { struct Card card; char pad[16]; };
struct Player { char pad[48]; struct Entry cards[5]; char tail[2004]; };
extern struct Player data_ov002_022cf08c[];
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022d008c[];
extern int data_ov002_022cd664[];
extern int func_ov002_02253600(int self, int arg1, int arg2);
extern int func_ov002_021ae3dc(int self, int idx);
extern void func_ov002_021df53c(int arg0, int arg1, int idx);
extern int func_ov002_021debec(void *arg0, int arg1, int arg2);
extern void func_ov002_0226afa4(int arg0, int arg1);
int func_ov002_021f9344(struct Node *self) {
 switch (data_ov002_022ce1a8.step) {
 case 0:
  if (self->index != data_ov002_022cf08c[self->owner & 1].cards[self->slot].card.index * 2 + data_ov002_022cf08c[self->owner & 1].cards[self->slot].card.flag) return -1;
  if (data_ov002_022cd664[self->owner] == 1) {
   *(int *)(data_ov002_022d008c + 0xd44) = func_ov002_02253600(self->owner, self->kind, 0) > 0;
  } else {
   if (func_ov002_02253600(self->owner, self->kind, 0) == 0)
    func_ov002_021ae3dc(0x142, self->index);
   else func_ov002_021ae3dc(0xec, self->index);
  }
  ++data_ov002_022ce1a8.step;
  return 0;
 case 1:
  if (*(int *)(data_ov002_022d008c + 0xd44)) {
   func_ov002_021df53c(self->owner, self->slot, self->index);
   func_ov002_021debec(self, self->owner, self->slot);
  } else {
   func_ov002_0226afa4(1-self->owner, 0x10d6);
   ++data_ov002_022ce1a8.step;
   return 0;
  }
  return 1;
 case 2: return -1;
 }
 return 1;
}

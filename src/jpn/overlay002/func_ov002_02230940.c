typedef unsigned short u16;
struct Ov002Self { u16 a; };
struct Node;
struct node;
extern int data_ov002_022cd314[];
extern int func_ov002_022574ac(void *arg0, int arg1);
extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int func_ov002_021c8390(int a, int b);
extern int func_ov002_021d5918(struct Ov002Self *arg0, int arg1, int arg2, int arg3, u16 arg4, u16 arg5);
int func_ov002_02230940(struct Ov002Self *self, int arg1) {
 int side = data_ov002_022cd314[1];
 int slot = data_ov002_022cd314[8];
 int packed, a, b;
 if (func_ov002_022574ac(self, arg1) == 0) return 0;
 if (func_ov002_0223de48((struct Node *)self, 0, 0) != 0) {
  packed = func_ov002_0223dda4((struct node *)self, 0);
  a = packed & 0xff;
  b = ((u16)packed >> 8) & 0xff;
  if (func_ov002_02257564((int)self, a, b) != 0) {
   func_ov002_021d5918(self, side, slot, self->a, 4, (u16)func_ov002_021c8390(a, b));
  }
 }
 return 0;
}

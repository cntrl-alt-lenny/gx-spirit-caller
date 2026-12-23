typedef unsigned short u16;
struct Node;
struct node;
extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int func_ov002_021de914(int a, int b, int c);

int func_ov002_02233258(struct Node *self)
{
    int v;
    int lo, hi;
    if (func_ov002_0223de48(self, 0, 0)) {
        v = func_ov002_0223dda4((struct node *)self, 0);
        lo = v & 0xff;
        hi = ((u16)v >> 8) & 0xff;
        if (func_ov002_02257564((int)self, lo, hi)) {
            func_ov002_021de914((int)self, lo, hi);
        }
    }
    return 0;
}

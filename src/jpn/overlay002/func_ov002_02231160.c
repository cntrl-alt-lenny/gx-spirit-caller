typedef unsigned short u16;
typedef unsigned char u8;
struct Entry { u16 id; u16 player:1; u16 index:5; u16 type:6; u16 rest:4; };
struct node;
struct Node;
typedef struct { u16 f_0; u16 f_2; } Self02210104;
extern int func_ov002_021bcf50(int self);
extern int func_ov002_021c194c(int, int, int);
extern int func_ov002_021c1c48(int a, int b, int c);
/* The original leaves the fourth, unused argument unspecified. */
extern void func_ov002_021d5c58();
extern void func_ov002_021d6f64(u16, u16);
extern int func_ov002_021de390(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_02210014(Self02210104 *self, int unused1);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_0223de48(struct Node *self, int idx, int *out);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern void func_ov002_0226b02c(int unused0, int unused1);
int func_ov002_02231160(struct Entry *self, int unused1) {
    int a, b, slot;
    int pair;
    if (self->type == 2) return func_ov002_02210014((Self02210104 *)self, unused1);
    if (func_ov002_0223de48((struct Node *)self, 0, 0)) {
        pair = func_ov002_0223dda4((struct node *)self, 0);
        a = (u8)pair;
        b = ((int)(u16)pair >> 8) & 0xff;
        if (func_ov002_02257564((int)self, a, b)) {
            slot = func_ov002_021bcf50(self->player);
            if (slot >= 0) {
                u8 s = slot;
                func_ov002_021d6f64((u16)((u8)self->player | ((u8)self->index << 8)), (u16)((u8)self->player | (s << 8)));
                func_ov002_021d5c58(self->player, (u16)((u8)self->player | (s << 8)), (u16)((u8)a | ((u8)b << 8)));
                if (a != self->player) {
                    if (func_ov002_021c1c48(a, b, a != self->player) == 0) {
                        if (func_ov002_021c194c(a, b, self->id)) func_ov002_0226b02c(a, b);
                    }
                }
            } else {
                func_ov002_021de390(self->player, self->index, 0, self->id);
            }
        }
    }
    return 0;
}


extern int func_0201942c(int id);
struct Pos { int x, y; };
extern void *func_0201e964(int, void *, struct Pos *, unsigned short, int, int, int, int, int, int, int, int);
extern unsigned char data_ov000_021c758c;
extern short data_020bef80[];
struct Item { char pad[0x2c]; void *image; };
struct Obj {
 int pad0[2]; struct Item *items[28];
 int xscale, yscale, x, y;
 int pad88[4];
 unsigned id:8, group:4, pad:5, mode:2, layer:5, pad2:3, visible:1, pad3:4;
};
void func_ov000_021acc58(struct Obj *p) {
 struct Pos pos;
 int start, i;
 if (!p->visible) return;
 start = p->group * 3;
 pos.x = p->x + 0x80000;
 pos.y = p->y + 0x60000;
 
 if (pos.x >= 0x17f000) return;
 if (pos.x <= -0x7f000) return;
 if (func_0201942c(p->id)) {
  pos.y += data_020bef80[((data_ov000_021c758c * 65535 / 255) >> 4) * 2] * 8;
  data_ov000_021c758c++;
 }
 for (i = start; i < start + 3; i++) {
  if (p->items[i])
   func_0201e964(2, p->items[i]->image, &pos, (unsigned short)i, 0, 0, p->layer, p->mode, p->xscale, p->yscale, 0, 0);
 }
}

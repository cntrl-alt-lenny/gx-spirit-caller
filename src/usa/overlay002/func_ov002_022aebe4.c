typedef union {
    unsigned short raw;
    struct { unsigned short side:1, kind:5, index:8, rest:2; } bits;
} Selection;
typedef struct Menu {
 unsigned short active;
 Selection selection;
 int pad[6];
 int slots[3];
 int pad28;
 int current;
 int changed;
 int pad34;
 int hover;
 int count;
 int pressed;
 int timer;
} Menu;
typedef Menu Sel;
typedef Menu Obj;
typedef struct { char pad[4]; int f4; char pad08[0x2c]; int f34; } ObjA16;
extern const struct { char pad[0x90]; Selection selection; } data_ov002_022d1830;
extern struct { char pad[0xd0]; int mode; int delay; } data_ov002_022d0e4c;
extern struct { char pad[0x52]; unsigned short keys, down, repeat; } data_02104acc;
extern ObjA16 data_ov002_022d10dc;
extern void func_020060f4(int *, int *);
extern void func_02006110(int *, int *);
extern unsigned int func_02006160(void);
extern unsigned int func_02006178(void);
extern void func_0202cdd0(void);
extern int func_020371b8(int, int, int, int);
extern int func_ov002_02259338(int, int, unsigned int);
extern void func_ov002_0225968c(int, int, int, int);
extern int func_ov002_022a15ec(ObjA16 *);
extern int func_ov002_022ae2f4(Menu *, int, int);
extern int func_ov002_022ae44c(Menu *, int, int);
extern void func_ov002_022ae608(Sel *, int);
extern void func_ov002_022ae884(Obj *, unsigned short);
extern void func_ov002_022aea24(void *);
extern void func_ov002_022aeab0(Obj *);
extern void func_ov002_022aeb08(void *, int);
static inline int busy(void) { return data_ov002_022d0e4c.delay > 0; }
void func_ov002_022aebe4(Menu *p)
{
 if (p->active != 0) {
  Selection sel = data_ov002_022d1830.selection;
  if (p->selection.raw != data_ov002_022d1830.selection.raw) {
   p->selection = sel;
   p->current = -1;
   func_ov002_022ae608(p, func_ov002_02259338(data_ov002_022d1830.selection.bits.side, data_ov002_022d1830.selection.bits.kind, data_ov002_022d1830.selection.bits.index));
   { int d = data_ov002_022d0e4c.delay;
     if (d < 1) d = 1;
     data_ov002_022d0e4c.delay = d; }
  }
 }
 p->hover = -1;
 if (p->active == 0) {
  int x,y;
  switch (busy()) { case 0: break; default: return; }
  if (func_02006178()) {
   func_020060f4(&x,&y);
   p->hover = func_ov002_022ae44c(p,x,y);
   return;
  }
  if (data_02104acc.keys & 2) { p->hover = 3; return; }
  if (data_02104acc.keys & 1) p->hover = 2;
  return;
 }
 if (p->timer > 0) {
  int value;
  if (--p->timer != 0) return;
  value = p->slots[p->current];
  if (value < 0) return;
  if (value >= 13) return;
  func_ov002_0225968c(p->selection.bits.side,p->selection.bits.kind,p->selection.bits.index,value);
  func_ov002_022ae884(p,0);
  data_ov002_022d0e4c.mode = 0;
  return;
 }
 p->pressed = 0;
 switch (busy()) { case 0: break; default: return; }
 if (func_ov002_022a15ec(&data_ov002_022d10dc)) return;
 if (func_02006178() || func_02006160()) {
  int x,y;
  func_02006110(&x,&y);
  p->hover = func_ov002_022ae44c(p,x,y);
  if (p->hover >= 0) {
   func_020060f4(&x,&y);
   if (p->hover == func_ov002_022ae44c(p,x,y)) {
    p->pressed = 1;
    if (func_02006160()) {
     switch (p->hover) {
      case 0: func_ov002_022aea24(p); break;
      case 1: func_0202cdd0(); break;
      case 4: func_ov002_022aeab0(p); break;
     }
    }
   }
  }
 }
 if (data_ov002_022d0e4c.mode == 1) {
  int old = p->current;
  if (func_02006178() || func_02006160()) {
   int x,y;
   func_02006110(&x,&y);
   if (func_ov002_022ae2f4(p,x,y) >= 0) {
    int hit;
    func_020060f4(&x,&y);
    hit = func_ov002_022ae2f4(p,x,y);
    if (hit == 0 && p->count != 0) {
     switch (p->slots[0]) { case 0: case 1: hit = 1; break; }
    }
    if (hit >= 0) {
     p->current = hit - 1;
     if (p->current >= 0) {
      p->pressed = 1;
      if (func_02006160()) {
       func_ov002_022aeb08(p,p->current);
       return;
      }
     }
    } else { data_ov002_022d0e4c.mode = 0; }
   }
  } else if (data_02104acc.repeat & 0x60) {
   int i;
   for(i=0;i<3;i++) {
    p->current = (p->current + 2) % 3;
    if (p->slots[p->current] >= 0) break;
   }
  } else if (data_02104acc.repeat & 0x90) {
   int i;
   if (p->current < 0) p->current = 0;
   for(i=0;i<3;i++) {
    p->current = (p->current + 1) % 3;
    if (p->slots[p->current] >= 0) break;
   }
  } else if (data_02104acc.down & 1) {
   if (p->current < 0) p->current = 0;
   func_ov002_022aeb08(p,p->current);
  } else if (data_02104acc.down & 2) {
   int d;
   data_ov002_022d0e4c.mode = 0;
   d = data_ov002_022d0e4c.delay;
   if (d < 4) d = 4;
   data_ov002_022d0e4c.delay = d;
   func_020371b8(0x42,-1,0,1);
  }
  if (old != p->current) {
   p->changed = 2;
   func_020371b8(0x38,-1,0,3);
  }
 }
}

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
extern const struct { char pad[0x90]; Selection selection; } data_ov002_022d1910;
extern struct { char pad[0xd0]; int mode; int delay; } data_ov002_022d0f2c;
extern struct { char pad[0x52]; unsigned short keys, down, repeat; } gKeys;
extern ObjA16 data_ov002_022d11bc;
extern void Touch_GetPoint(int *, int *);
extern void Touch_GetStartPoint(int *, int *);
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);
extern void CardText_TurnPage(void);
extern int Sound_PlayEffect(int, int, int, int);
extern int func_ov002_02259420(int, int, unsigned int);
extern void func_ov002_02259774(int, int, int, int);
extern int func_ov002_022a16fc(ObjA16 *);
extern int func_ov002_022ae430(Menu *, int, int);
extern int func_ov002_022ae588(Menu *, int, int);
extern void func_ov002_022ae744(Sel *, int);
extern void func_ov002_022ae9c0(Obj *, unsigned short);
extern void func_ov002_022aeb60(void *);
extern void func_ov002_022aebec(Obj *);
extern void func_ov002_022aec44(void *, int);
static inline int busy(void) { return data_ov002_022d0f2c.delay > 0; }
void func_ov002_022aed20(Menu *p)
{
 if (p->active != 0) {
  Selection sel = data_ov002_022d1910.selection;
  if (p->selection.raw != data_ov002_022d1910.selection.raw) {
   p->selection = sel;
   p->current = -1;
   func_ov002_022ae744(p, func_ov002_02259420(data_ov002_022d1910.selection.bits.side, data_ov002_022d1910.selection.bits.kind, data_ov002_022d1910.selection.bits.index));
   { int d = data_ov002_022d0f2c.delay;
     if (d < 1) d = 1;
     data_ov002_022d0f2c.delay = d; }
  }
 }
 p->hover = -1;
 if (p->active == 0) {
  int x,y;
  switch (busy()) { case 0: break; default: return; }
  if (Touch_IsHeld()) {
   Touch_GetPoint(&x,&y);
   p->hover = func_ov002_022ae588(p,x,y);
   return;
  }
  if (gKeys.keys & 2) { p->hover = 3; return; }
  if (gKeys.keys & 1) p->hover = 2;
  return;
 }
 if (p->timer > 0) {
  int value;
  if (--p->timer != 0) return;
  value = p->slots[p->current];
  if (value < 0) return;
  if (value >= 13) return;
  func_ov002_02259774(p->selection.bits.side,p->selection.bits.kind,p->selection.bits.index,value);
  func_ov002_022ae9c0(p,0);
  data_ov002_022d0f2c.mode = 0;
  return;
 }
 p->pressed = 0;
 switch (busy()) { case 0: break; default: return; }
 if (func_ov002_022a16fc(&data_ov002_022d11bc)) return;
 if (Touch_IsHeld() || Touch_IsReleased()) {
  int x,y;
  Touch_GetStartPoint(&x,&y);
  p->hover = func_ov002_022ae588(p,x,y);
  if (p->hover >= 0) {
   Touch_GetPoint(&x,&y);
   if (p->hover == func_ov002_022ae588(p,x,y)) {
    p->pressed = 1;
    if (Touch_IsReleased()) {
     switch (p->hover) {
      case 0: func_ov002_022aeb60(p); break;
      case 1: CardText_TurnPage(); break;
      case 4: func_ov002_022aebec(p); break;
     }
    }
   }
  }
 }
 if (data_ov002_022d0f2c.mode == 1) {
  int old = p->current;
  if (Touch_IsHeld() || Touch_IsReleased()) {
   int x,y;
   Touch_GetStartPoint(&x,&y);
   if (func_ov002_022ae430(p,x,y) >= 0) {
    int hit;
    Touch_GetPoint(&x,&y);
    hit = func_ov002_022ae430(p,x,y);
    if (hit == 0 && p->count != 0) {
     switch (p->slots[0]) { case 0: case 1: hit = 1; break; }
    }
    if (hit >= 0) {
     p->current = hit - 1;
     if (p->current >= 0) {
      p->pressed = 1;
      if (Touch_IsReleased()) {
       func_ov002_022aec44(p,p->current);
       return;
      }
     }
    } else { data_ov002_022d0f2c.mode = 0; }
   }
  } else if (gKeys.repeat & 0x60) {
   int i;
   for(i=0;i<3;i++) {
    p->current = (p->current + 2) % 3;
    if (p->slots[p->current] >= 0) break;
   }
  } else if (gKeys.repeat & 0x90) {
   int i;
   if (p->current < 0) p->current = 0;
   for(i=0;i<3;i++) {
    p->current = (p->current + 1) % 3;
    if (p->slots[p->current] >= 0) break;
   }
  } else if (gKeys.down & 1) {
   if (p->current < 0) p->current = 0;
   func_ov002_022aec44(p,p->current);
  } else if (gKeys.down & 2) {
   int d;
   data_ov002_022d0f2c.mode = 0;
   d = data_ov002_022d0f2c.delay;
   if (d < 4) d = 4;
   data_ov002_022d0f2c.delay = d;
   Sound_PlayEffect(0x42,-1,0,1);
  }
  if (old != p->current) {
   p->changed = 2;
   Sound_PlayEffect(0x38,-1,0,3);
  }
 }
}

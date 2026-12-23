typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
struct Ov002Self {
 u16 f0; u16 b0:1; u16 rest2:15;
 u16 pad4:2; u16 blocked:1; u16 rest4:13;
 u16 pad6;
 u16 arr8[4]; u16 saved;
};
struct Self; struct Node; struct node; struct Record;
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Row { u32 id:13; u32 bit:1; u32 pad:8; u32 value:8; u32 rest:2; u16 pad4, face, active; char tail[10]; };
struct Side { char pad[0x30]; struct Row rows[5]; char tail[2004]; };
struct Ent { u32 number:9; u32 side:1; u32 slot:4; u32 face:1; u32 active:1; u32 flag:1; u32 flag2:1; u32 rest:14; };
struct Global { char pad[0x5a8]; int state; int count; int value; };
extern struct Global data_ov002_022ce288;
extern struct Side data_ov002_022cf16c[];
extern char data_ov002_022cf1a2[], data_ov002_022cf1a4[];
extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_021af9d0(int player, int phase, int card, int arg);
extern int *func_ov002_021afb74(void);
extern void func_ov002_021afffc(s32 id);
extern int func_ov002_021bb068(int id);
extern int func_ov002_021bc6c4(int arg0);
extern int func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021d6808(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
extern void func_ov002_021d6c98(struct Ov002Self *self, int player, int idx);
extern void func_ov002_021d8840(unsigned player, unsigned mask);
extern int func_ov002_021e286c(int arg0);
extern int func_ov002_021e2b1c(int arg0);
extern void func_ov002_021e2b3c(int unused0);
/* Original does not supply the unused argument. */
extern void func_ov002_021e2c5c();
/* Both callbacks for 0x1362 take (self, arg1) in the dispatch table.
 * This call forwards r1 even though the C callee only uses self. */
extern int func_ov002_02202030(struct Self *self, int arg1);
extern u16 func_ov002_0223de94(struct node *arg0, int arg1);
extern int func_ov002_0223df38(struct Node *self, int idx, int *out);
extern void func_ov002_02244fe4(int a, u32 b);
extern int func_ov002_0225368c(int ctx, int card_id, int arg2);
extern void func_ov002_0226b054(int arg0);
extern void func_ov002_0227ac64(int a, struct Record *b, int c, int d, u32 e);
int func_ov002_02218fa8(struct Ov002Self *self, int arg1) {
 struct Ent entry;
 int packed, count, idx, off, rowoff;
 int i, j, event;
 if (self->blocked) return 0;
 switch (data_ov002_022ce288.state) {
 case 128:
  if (!func_ov002_02202030((struct Self *)self, arg1)) return 0;
  if (!func_ov002_0223df38((struct Node *)self, 0, 0)) return 0;
  if (func_ov002_0225368c(self->b0, self->f0, 0)<2) {
   func_ov002_021ae400(self->b0, 13); return 110;
  }
  self->saved = ((struct Slot *)&self->arr8[0])->number;
  packed = func_ov002_0223de94((struct node *)self, 0);
  self->arr8[0] = (unsigned char)((u16)packed>>8);
  return 126;
 case 126:
  func_ov002_021ae400(self->b0, 32); return 125;
 case 125:
  func_ov002_021af9d0(self->b0, 8, self->f0, 0); return 124;
 case 124:
  idx = self->arr8[0];
  off = (self->b0 & 1)*0x868;
  rowoff = idx*20;
  data_ov002_022ce288.value = *(u16 *)(data_ov002_022cf1a4+off+rowoff)+(*(u16 *)(data_ov002_022cf1a2+off+rowoff)<<1);
  if (func_ov002_021bb068(0x135d)) {
   if (*(u16 *)(data_ov002_022cf1a2+(self->b0 & 1)*0x868+self->arr8[0]*20) == 0)
    func_ov002_021d6808(self, self->b0, self->arr8[0], 0, 0);
  } else func_ov002_021d6c98(self, self->b0, self->arr8[0]);
  data_ov002_022ce288.count = 0; return 123;
 case 123:
  count = data_ov002_022ce288.count;
  if (count<2) {
   idx = func_ov002_021bc6c4(self->b0);
   func_ov002_021afffc(count+1);
   func_ov002_021e2b1c(15);
   func_ov002_0227ac64(self->b0, (struct Record *)func_ov002_021afb74(), 0, 1, 0);
   self->arr8[count+1] = idx;
   data_ov002_022ce288.count++; return 123;
  }
  data_ov002_022ce288.count = 0; return 122;
 case 122:
  for (i = 0; i < 3; i++) func_ov002_021d59cc(self->b0, self->arr8[i], self->f0, 1, 0);
  return 121;
 case 121:
  func_ov002_021d8840(self->b0, (1<<self->arr8[0])|(1<<self->arr8[1])|(1<<self->arr8[2]));
  return 120;
 case 120:
  func_ov002_021e2b3c((int)self);
  for (j = 0; j < 3; j++) {
   idx = self->arr8[j];
   entry.side = self->b0;
   entry.slot = idx;
   entry.active = data_ov002_022cf16c[self->b0 & 1].rows[idx].active;
   entry.face = data_ov002_022cf16c[self->b0 & 1].rows[idx].face;
   entry.number = data_ov002_022cf16c[self->b0 & 1].rows[idx].value*2+data_ov002_022cf16c[self->b0 & 1].rows[idx].bit;
   entry.flag = 0; entry.flag2 = 0;
   if (entry.number == self->saved) {
    if (data_ov002_022ce288.value != entry.active+(entry.face<<1)) {
     event = 0;
     if (entry.active != (data_ov002_022ce288.value&1)) {
      if (!entry.active) event = 9;
     } else event = 11;
     if (event) func_ov002_02244fe4((u16)event, *(u32 *)&entry);
    }
   } else func_ov002_02244fe4(8, *(u32 *)&entry);
  }
  func_ov002_021e2c5c();
  func_ov002_021e286c(self->b0); return 0;
 case 110: func_ov002_0226b054(1-self->b0); return 100;
 case 100: func_ov002_021e286c(self->b0); return 0;
 default: return 0;
 }
}


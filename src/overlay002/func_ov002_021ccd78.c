typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u32 id:13; u32 rest:19; u16 x; u16 face; u16 mode; u16 chain; char pad[8]; } Entry;
typedef struct { u16 flags, t, v, u; char pad[0x804]; int active, state; } State;
extern State data_ov002_022ce950;
extern unsigned char data_ov002_022cf16c[], data_ov002_022cd73c[], data_ov002_022d016c[], data_ov002_022cf288[];
extern int data_ov002_022cf1ac[];
extern int func_ov002_021b0c04(int self, int arg1);
extern void func_ov002_021b20cc(int idx, u16 id, int flag);
extern void func_ov002_021b2be8(int a, int b);
extern int func_ov002_021b9ecc(int player, int idx);
extern void func_ov002_021c9b80(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern int func_ov002_0229c7f8(int arg);
void func_ov002_021ccd78(void) {
 int f = (data_ov002_022ce950.flags & 0x8000) ? 1 : 0;
 int t = data_ov002_022ce950.t;
 int id;
 int v = data_ov002_022ce950.v;
 Entry *e = (Entry *)(data_ov002_022cf16c + (f & 1) * 0x868 + 0x30 + t * 0x14);
 int u = data_ov002_022ce950.u;
 if ((u16)e->id == 0) { data_ov002_022ce950.active = 0; return; }
 switch (data_ov002_022ce950.state) {
 case 0:
  if (u != 0 && v == 0) func_ov002_0229ade0(0x46, f, 1 - e->face, 0);
  (data_ov002_022ce950.state)++;
  break;
 case 1:
  if (func_ov002_0229c7f8(0x46) != 0) return;
  if (u != 0 && v != 0) func_ov002_021c9b80(f,t,2,1);
  { int mode = v ^ e->mode; int face = 1 - e->face;
    int flag = (u == 0 && v != 0) ? 1 : 0;
    func_ov002_0229ade0(0x1a,(u16)((f & 1) | ((t & 31) << 1) | ((mode & 1) << 14) | ((face & 1) << 15)),flag,0);
  }
  (data_ov002_022ce950.state)++;
  break;
 case 2:
  if (func_ov002_0229c7f8(0x1a) != 0) return;
  e->face = !e->face;
  e->mode = v ^ e->mode;
  if (e->mode == 0 && v != 0) {
   func_ov002_021b2be8(f,t);
   if (f == *(int *)(data_ov002_022cd73c + 4)) func_ov002_021b0c04(0x1c,1);
  }
  if (e->face != 0 && func_ov002_021b9ecc(f,t) == 0x1743) {
   int i, j;
   id = (unsigned char)f | ((unsigned char)t << 8);
   for (i=0;i<2;i++) {
    unsigned char *p = data_ov002_022cf16c + (i & 1) * 0x868;
    for (j=0;j<=4;j++) { func_ov002_021b20cc(*(u16 *)(p + 0x3a),id,1); p += 0x14; }
   }
  }
  if (*(int *)(data_ov002_022d016c + 0xcf8) == 2) *(int *)(data_ov002_022cf288 + (*(int *)(data_ov002_022d016c + 0xcec) & 1) * 0x868) |= 0x100000;
  if (v != 0) {
   func_ov002_021c9b80(f,t,0x13,e->mode);
   *(int *)((char *)data_ov002_022cf1ac + (f & 1) * 0x868 + t * 0x14) |= 0x100;
  }
  func_ov002_0229ade0(0x24,0,0,0);
  data_ov002_022ce950.active = 0;
  break;
 }
}

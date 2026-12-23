typedef unsigned int u32;
typedef struct {
 unsigned char pad[8];
 unsigned char state;
 unsigned char pad9[0x1f];
 u32 sent;
 unsigned short pending;
 unsigned short pad2e;
 u32 position;
 u32 field34;
} Conn;
extern int func_02070708(int a, int b, int c, int d, int e, int f);
extern void func_02074374(void);
extern unsigned long long func_02092fc8(void);
extern int (*data_0219ee34)(void);
int func_020704ec(int a, u32 b, int c, int d, Conn *p) {
 int total = 0;
 int delta;
 int idle = 0;
 int last;
 int start;
 p->field34 = 0;
 last = (u32)(func_02092fc8() >> 16);
 while (data_0219ee34() && b != 0 && p->state == 4 && (int)((u32)(func_02092fc8() >> 16) - last) < 159) {
  u32 oldsent = p->sent;
  func_02070708(a, b, c, d, (int)p, idle);
  start = (u32)(func_02092fc8() >> 16);
  do {
   func_02074374();
  } while (data_0219ee34() && p->state == 4 && p->sent != p->position && (int)((u32)(func_02092fc8() >> 16) - start) < 15 && (!idle || p->pending == 0));
  delta = p->position - oldsent;
  total += delta;
  if (delta != 0) last = (u32)(func_02092fc8() >> 16);
  p->sent = p->position;
  if (p->state == 4 && p->pending == 0 && delta == 0) {
   if (idle == 0) {
    start = (u32)(func_02092fc8() >> 16);
    while (data_0219ee34() && (int)((u32)(func_02092fc8() >> 16) - start) < 15) {
     func_02074374();
     if (p->pending != 0) break;
    }
    if (p->pending == 0) idle = 1;
   }
  } else idle = 0;
  if (delta < b) { a += delta; b -= delta; }
  else { u32 n = delta - b; a = c + n; b = d - n; c = 0; d = 0; }
 }
 return total;
}





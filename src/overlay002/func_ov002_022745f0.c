typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Phase { u32 phase:8; u32 rest:24; };
struct State {
 u32 side:1; u32 spare:5; u32 mode:2; u32 id:15; u32 index:9;
 u16 pad4; u16 saved; u8 flag; char pad9[7]; u16 list[4];
 struct Phase step;
};
extern struct State data_ov002_022cd300;
extern int data_ov002_022cd744[];
extern struct { char pad[0xd44]; int result; char pad2[0x28]; int side, index, extra; } data_ov002_022d016c;
struct Slot { u32 id:13; u32 bit:1; u32 spare2:8; u32 value:8; u32 spare3:2; char pad[16]; };
struct Player { char pad[0x30]; struct Slot cards[11]; char tail[0x75c]; };
extern struct Player data_ov002_022cf16c[];
extern int func_ov002_021ae484(int x);
extern void func_ov002_022592ec(int arg0);
extern int func_ov002_022593f4(void);
extern int func_ov002_02271524(int player, int a, int b);
extern void func_ov002_02290500(int a, int b, int (*callback)(int,int,int));
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern void func_ov002_0229cf10(char *dst, const char *fmt, int val);
int func_ov002_022745f0(void) {
 char buf[256];
 int side, index;
 switch(data_ov002_022cd300.step.phase) {
 case 0:
  data_ov002_022cd300.step.phase++;
 case 1:
  if(data_ov002_022cd744[data_ov002_022cd300.side] == 1) data_ov002_022d016c.result = 1;
  else { func_ov002_0229cf10(buf, (const char *)2, 2); func_ov002_021ae484((int)buf); }
  data_ov002_022cd300.flag = 0;
  data_ov002_022cd300.step.phase++;
  return 0;
 case 2:
  if(data_ov002_022d016c.result == 0) return -1;
 case 4:
  if(data_ov002_022cd744[data_ov002_022cd300.side] == 1)
   func_ov002_02290500(data_ov002_022cd300.side, data_ov002_022cd300.id, func_ov002_02271524);
  else func_ov002_022592ec((int)func_ov002_02271524);
  data_ov002_022cd300.step.phase++;
  return 0;
 case 3:
 case 5:
  if(func_ov002_022593f4() != 0) {
   side = data_ov002_022d016c.side;
   index = data_ov002_022d016c.index + data_ov002_022d016c.extra;
   func_ov002_0229ade0(0x28, side, index, data_ov002_022cf16c[side & 1].cards[index].value * 2 + data_ov002_022cf16c[side & 1].cards[index].bit);
   data_ov002_022cd300.list[data_ov002_022cd300.flag++] = (u8)side | ((u8)index << 8);
   data_ov002_022cd300.step.phase++;
   return 0;
  }
  func_ov002_0229ade0(0x29, 0, 0, 0);
  data_ov002_022cd300.step.phase = 1;
  return 0;
 case 6:
  data_ov002_022cd300.saved = data_ov002_022cd300.id;
  return 1;
 }
 return 0;
}

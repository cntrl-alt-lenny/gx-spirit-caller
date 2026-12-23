typedef unsigned short u16;
struct Card { u16 id; u16 player:1; u16 slot:5; u16 pad:8; u16 other:1; u16 top:1; u16 pad4:6; u16 index:9; u16 top4:1; };
struct S0220ae74;
struct Ov002Self;
struct F0220bcdc_Self;
struct Self0220;
typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff500;
struct Player { int value; char pad[0x864]; };
extern struct Player data_ov002_022cf09c[];
extern int func_ov002_021bcfbc(int arg0);
extern int func_ov002_021f4994(struct Card *self, void *arg);
/* The original keeps r1 live for 021ff410, 0220b6bc and 0220cce4.
 * Their C definitions only use the first argument. */
extern int func_ov002_021ff410(S021ff500 *p, void *arg);
extern int func_ov002_0220ad84(struct S0220ae74 *self, int arg);
extern int func_ov002_0220b6bc(struct Ov002Self *self, void *arg);
extern int func_ov002_0220bbec(struct F0220bcdc_Self *self, int arg1);
extern int func_ov002_0220cce4(struct Self0220 *self, void *arg);
extern int func_ov002_022576f4(void *self);
int func_ov002_021fabcc(struct Card *self, void *arg) {
 switch (self->id) {
 case 0x13e3:
  if (func_ov002_021bcfbc(self->player)==0) return -1;
  if (func_ov002_022576f4(self)==0) return -1;
  break;
 case 0x1445:
  if (data_ov002_022cf09c[self->player & 1].value==0) return -1;
  break;
 case 0x17cc: case 0x197d:
  if (func_ov002_0220bbec((struct F0220bcdc_Self *)self,(int)arg)==0) return -1;
  break;
 case 0x190a:
  if (func_ov002_0220ad84((struct S0220ae74 *)self,(int)arg)==0) return -1;
  break;
 case 0x1951:
  if (func_ov002_0220b6bc((struct Ov002Self *)self, arg)==0) return -1;
  break;
 case 0x197c:
  if (func_ov002_021ff410((S021ff500 *)self, arg)==0) return -1;
  break;
 case 0x1a28:
  if (func_ov002_0220cce4((struct Self0220 *)self, arg)==0) return -1;
  break;
 }
 return func_ov002_021f4994(self,arg);
}

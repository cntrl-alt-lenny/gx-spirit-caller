typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
struct Obj {
 u16 id;
 u16 side:1; u16 index:5; u16 rest:10;
 u16 pad4:2; u16 disabled:1; u16 flagged:1; u16 pad4a:2; u16 value:9; u16 pad4b:1;
 u16 pad6:8; u16 kind:8;
};
struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; };
struct State { u32 side:1; u32 slot:4; u32 rest:27; };
struct Node0223def4 { char pad[8]; u16 arr8[5]; u16 f18; };
typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;
struct Slot { struct Record card; char pad[16]; };
struct Player { char pad[0x30]; struct Slot slots[11]; char tail[0x75c]; };
extern struct Player data_ov002_022cf16c[];
extern char data_ov002_022ce288[];
extern struct State data_ov002_022cd300;
extern unsigned int func_0202b8c0(int id);
extern u32 func_ov002_021b947c(u32 key);
extern int func_ov002_021b9b64(int unused0);
extern int func_ov002_021c33e4(int a,int b,int c);
extern int func_ov002_021c3608(int a,int b,int c);
extern int func_ov002_021d59cc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
/* The thunk takes only three inputs here and overwrites r3. */
extern int func_ov002_021d5d48();
extern void func_ov002_021e2b3c(int unused0);
extern void func_ov002_021e2c5c(int unused0);
extern int func_ov002_021ff3bc(S021ff3bc *p,int unused1);
extern int func_ov002_0223def4(struct Node0223def4 *self,int idx);
extern void func_ov002_0227ac64(int a,struct Record *b,int c,int d,u32 e);
int func_ov002_0221a404(struct Obj *self,int unused1) {
 int side = self->side;
 int index = self->index;
 struct Record *rec = &data_ov002_022cf16c[side & 1].slots[index].card;
 int key, mode, ok;
 u32 packed;
 int high, a;
 if (self->value != rec->value*2+rec->bit) return 0;
 switch (*(int *)(data_ov002_022ce288+0x5a8)) {
 case 0x80:
  if (!self->disabled && func_ov002_021ff3bc((S021ff3bc *)self,unused1) && self->kind == 1) {
   key = func_ov002_0223def4((struct Node0223def4 *)self,0);
   packed = func_ov002_021b947c(key);
   a = (u8)packed;
   high = (u16)(packed >> 16);

   if (self->id != 0x1a36) ok = (u8)((u16)packed >> 8) == 14 && func_ov002_021c33e4(self->side,a,high);
   else ok = (u8)((u16)packed >> 8) == 15 && func_ov002_021c3608(self->side,a,high);
   if (ok) {
    mode = 2;
    func_ov002_021e2b3c(ok);
    switch (self->id) {
    case 0x1366: case 0x137d: case 0x15e6: case 0x1b65: mode = 0; break;
    case 0x17b7: mode = 1; break;
    }
    func_ov002_0227ac64(self->side,(struct Record *)func_ov002_021b9b64(key),1,mode,0);
    return 0x7f;
   }
  }
  if (func_0202b8c0(self->id) == 3) self->flagged = 1;
  return 0;
 case 0x7f:
  switch (self->id) {
  case 0x137d: case 0x17b7: case 0x1a36: case 0x1a9b: case 0x1b65:
   func_ov002_021d59cc(self->side,data_ov002_022cd300.slot,(u16)((u8)self->side | ((u8)self->index << 8)),0x17,0);
   break;
  case 0x1366: case 0x15e6: case 0x1880: case 0x1881: case 0x19d7:
   func_ov002_021d5d48(self->side,(u16)((u8)self->side | ((u8)self->index << 8)),(u16)((u8)self->side | ((u8)data_ov002_022cd300.slot << 8)));
   break;
  }
  return 0x64;
 case 0x64:
  func_ov002_021e2c5c((int)self);
  return 0;
 }
 return 0;
}

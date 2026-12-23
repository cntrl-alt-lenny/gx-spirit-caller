typedef unsigned short u16;
struct S { u16 id; u16 side:1; u16 rest:15; };
struct Player { char pad[12]; unsigned count; char tail[2136]; };
extern char data_ov002_022cf098[];
extern struct Player data_ov002_022cf08c[];
extern int func_ov002_022579d0(int a, int b);
extern int func_ov002_021baf88(int id);
extern int func_ov002_021ca1d8(int a);
extern int func_ov002_02253600(int self, int arg1, int arg2);
int func_ov002_0220ac88(struct S *self) {
 unsigned i;
 if (func_ov002_022579d0((int)self, 1-self->side)==0) return 0;
 if (func_ov002_022579d0((int)self, self->side)==0) return 0;
 if (func_ov002_021baf88(0x13f2)!=0) return 0;
 if (func_ov002_021ca1d8(self->side)==0) return 0;
 i=0;
 if (i<*(unsigned *)(data_ov002_022cf098+(self->side&1)*0x868)) {
 do {
  if(func_ov002_02253600(self->side,self->id,i)!=0) return 2;
  i++;
 } while(i<data_ov002_022cf08c[self->side&1].count);
 }
 return 0;
}


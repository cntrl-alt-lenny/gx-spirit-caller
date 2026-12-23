typedef unsigned short u16;
typedef unsigned int u32;
struct Self { u16 id; u16 side:1; u16 rest:15; u16 f4, f6, f8; };
struct State { char pad[0x5a8]; int phase; };
struct Entry { u32 id:13; u32 rest:19; };
struct Row { char pad[0x120]; struct Entry entries[1]; };
extern struct State data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
extern int func_0202df24(int a, int b);
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021c3a04(int arg0, int arg1);
extern void func_ov002_021d7880(void *arg0, int arg1, int arg2);
extern int func_ov002_021e26d0(int self_thing, int arg1);
extern void func_ov002_021e2a4c(int unused0);
/* Original leaves the unused input in r0 from the preceding loop. */
extern void func_ov002_021e2b6c();
extern int func_ov002_022574ac(void *arg0, int arg1);
extern void func_ov002_0226ae48(int arg0, int arg1, int arg2);
int func_ov002_0222f34c(struct Self *self, int arg1) {
 u32 i;
 int id = self->f8;
 switch(data_ov002_022ce1a8.phase) {
 case 0x80:
  if(func_ov002_022574ac(self,arg1)==0) return 0;
  func_ov002_021e26d0(1-self->side,1);
  if(func_ov002_021c3a04(1-self->side,(u16)id)==0) return 0x78;
  func_ov002_021ae320(self->side,0x106);
  return 0x7f;
 case 0x7f:
  func_ov002_021e2a4c((int)self);
  i=0;
  if(i<*(u32 *)(data_ov002_022cf098 + ((1-self->side)&1)*0x868)) do {
   if(func_0202df24(((struct Row *)(data_ov002_022cf08c+((1-self->side)&1)*0x868))->entries[i].id,id)!=0)
    func_ov002_021d7880((void *)(1-self->side),i,1);
   i++;
  } while(i<*(u32 *)(data_ov002_022cf08c + ((1-self->side)&1)*0x868 + 0xc));
  func_ov002_021e2b6c();
  return 0x64;
 case 0x78:
  func_ov002_021ae320(self->side,0x11);
  return 0x77;
 case 0x77:
  if(self->id==0x1803) func_ov002_0226ae48(self->side,0,1);
  return 0x64;
 case 0x64:
  func_ov002_021e26d0(1-self->side,0);
  return 0;
 }
 return 0;
}



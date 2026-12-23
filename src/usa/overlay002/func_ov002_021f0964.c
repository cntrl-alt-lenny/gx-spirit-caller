typedef unsigned short u16;
typedef unsigned int u32;
struct Self { u16 id; u16 side:1; u16 slot:5; u16 pad:6; u16 mode:2; u16 top:2; u16 low:6; u16 value:9; u16 high:1; u16 low6:8; u16 f6:8; u16 f8; u16 f10; };
struct Cmd { u16 id; u16 side:1; u16 slot:5; u16 pad:6; u16 mode:2; u16 top:2; u16 low:6; u16 value:9; u16 high:1; int rest[4]; };
struct Slot { u32 id:13; u32 flag:1; u32 pad:8; u32 value:8; u32 high:2; char tail[16]; };
struct Table { char pad[0x30]; struct Slot slots[5]; };
struct Entry { u16 id:13; u16 pad:3; u16 extra; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern struct Entry data_ov002_022d0170[];
extern int func_ov002_021c22cc(int player,int index);
extern int func_ov002_021c92ec(int a,int b,int bit);
extern int func_ov002_021ba024(int a,int b,int c);
extern int func_ov002_021c8860(int player, int slot);
extern int func_ov002_021e788c(void *self,int player,int idx);
extern int func_ov002_021b9dec(int a,int b);
extern unsigned int func_0202b824(int id);
extern int func_0202f290(int x);
extern int func_0202f3bc(int x);
int func_ov002_021f0964(struct Self *self,int player,int idx) {
 int row,off;
 if(idx>=5) return 0;
 if(self->side!=player) return 0;
 row=(player&1)*0x868;
 off=idx*20;
 if(*(u16 *)(data_ov002_022cf0c4+row+off)==0) return 0;
 switch(self->id) {
 case 0x17e1:
  if(func_ov002_021c22cc(player,idx)==0) return 0;
  { struct Slot *s=(struct Slot *)(data_ov002_022cf08c+row+0x30+off);
    if(s->value*2+s->flag==self->value) return 0; }
  return func_ov002_021c92ec(player,idx,4);
 case 0x180e:
  if(func_ov002_021c22cc(player,idx)==0) return 0;
  return func_ov002_021ba024(player,idx,0x1806);
 case 0x1938:
  if(func_ov002_021c8860(player,idx)!=15) return 0;
  if(self->f8!=0) {
   struct Cmd cmd; int *z=(int *)&cmd;
   z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
   cmd.side=(u16)player; cmd.slot=11; cmd.id=self->f8;
   cmd.value=self->f10; cmd.mode=0;
   if(func_ov002_021e788c(&cmd,player,idx)!=1) return 0;
  }
  return 1;
 case 0x1979:
  if(self->f6) {
   struct Cmd cmd; int *z=(int *)&cmd;
   z[0]=0; z[1]=0; z[2]=0; z[3]=0; z[4]=0; z[5]=0;
   cmd.side=(u16)player; cmd.slot=11;
   cmd.id=data_ov002_022d0170[self->f10].id;
   cmd.value=self->f10; cmd.mode=0;
   if(func_ov002_021e788c(&cmd,player,idx)!=1) return 0;
  }
  return 1;
 case 0x1a5b:
  if(func_0202b824(((struct Table *)(data_ov002_022cf08c+row))->slots[idx].id)==7) {
   if(func_0202f290(func_ov002_021b9dec(player,idx))!=0) return 1;
  }
  return 0;
 case 0x1a76:
  return func_0202f3bc(func_ov002_021b9dec(player,idx));
 }
 return 1;
}






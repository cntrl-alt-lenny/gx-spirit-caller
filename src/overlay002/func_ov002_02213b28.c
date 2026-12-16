typedef unsigned short u16;
typedef unsigned char u8;
struct Input {
 u16 card;
 u16 player:1; u16 row:5; u16 rest2:10;
 u16 pad4:2; u16 disabled:1; u16 pad5:3; u16 number:9; u16 pad6:1;
};
struct Node;
struct Row { unsigned id:13; unsigned low:1; unsigned pad:8; unsigned high:8; unsigned rest:2; u16 pad4, pad6, status; char tail[10]; };
struct Table { char prefix[48]; struct Row rows[1]; };
struct Player { char prefix[48]; struct Row rows[11]; char tail[1884]; };
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[];
extern unsigned int func_0202b878(int id);
extern void func_ov002_021d6714(int,int,int);
extern int func_ov002_021de4b0(int,int,int);
extern int func_ov002_021df708(int,int);
extern int func_ov002_021e2b1c(int);
extern int func_ov002_0223df38(struct Node *,int,int *);
int func_ov002_02213b28(struct Input *self, struct Input *other) {
 int out;
 int player, row, id, i;
 int sideOffset, rowOffset;
 int ownrow;
 struct Table *initial;
 struct Player *players = (struct Player *)data_ov002_022cf16c;
 if(self->disabled) return 0;
 if(other==0) return 0;
 if(other->player==self->player) return 0;
 ownrow=self->row;
 initial=(struct Table *)(data_ov002_022cf16c+(self->player & 1)*0x868);
 if(self->number != initial->rows[ownrow].high*2 + initial->rows[ownrow].low) return 0;
 switch(other->card) {
 case 0xffa: case 0x1086: case 0x12e6: case 0x132d: case 0x134c: case 0x134d: case 0x1364: case 0x149b: case 0x16b8:
  func_ov002_0223df38((struct Node *)other,0,&out);
  player=out & 0xff;
  sideOffset=(player & 1)*0x868;
  row=((int)(u16)out >> 8)&0xff;
  rowOffset=(short)row*20;
  id=(u16)((struct Row *)(data_ov002_022cf16c+sideOffset+0x30+rowOffset))->id;
  if(id==0) return 0;
  if(player==self->player && row==self->row) return 0;
  if(func_0202b878(id)==0x17) {
   if(*(u16 *)(data_ov002_022cf1a4+sideOffset+rowOffset)==0) {
    func_ov002_021d6714(player,row,1);
    func_ov002_021df708(self->player,id);
    func_ov002_021e2b1c(30);
    func_ov002_021d6714(player,row,0);
   }
   func_ov002_021de4b0((int)self,self->player,self->row);
  }
  *(u16 *)((char *)other+4) |= 0x10;
  return 0;
 case 0x11f0:
  for(i=0;i<2;i++) {
   int rowOffset2, id2;
   int player2;
   u8 row2;
   unsigned base2;
   func_ov002_0223df38((struct Node *)other,i,&out);
   player2=out & 0xff;
   row2=(int)(u16)out >> 8;
   rowOffset2=(short)row2*20;
   base2=(player2 & 1)*0x868+(unsigned)data_ov002_022cf16c;
   id2=(u16)((struct Row *)((char *)base2+rowOffset2+0x30))->id;
   if(id2 && func_0202b878(id2)==0x17 && *(u16 *)(base2+rowOffset2+0x38)==0) {
    func_ov002_021d6714(player2,row2,1);
    func_ov002_021df708(self->player,id2);
    func_ov002_021e2b1c(30);
    func_ov002_021d6714(player2,row2,0);
   }
  }
  *(u16 *)((char *)other+4) |= 0x10;
  return 0;
 case 0x1246: case 0x131b: case 0x131c: case 0x1321: {
  struct Player *players = (struct Player *)data_ov002_022cf16c;
  for(i=5;i<=10;i++) {
   id=(u16)players[self->player & 1].rows[i].id;
   if(id && func_0202b878(id)==0x17 && players[self->player & 1].rows[i].status==0) {
    func_ov002_021d6714(self->player,i,1);
    func_ov002_021df708(self->player,id);
    func_ov002_021e2b1c(30);
    func_ov002_021d6714(self->player,i,0);
   }
  }
  *(u16 *)((char *)other+4) |= 0x10;
  return 0;
 }
 }
 return 0;
}

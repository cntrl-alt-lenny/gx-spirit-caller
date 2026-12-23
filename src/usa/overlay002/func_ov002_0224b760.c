extern unsigned int func_0202b824(int id);
extern int func_0202b92c(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021b3ef8(int a,int b,int c,int d);
extern int func_ov002_021ca360(int a,int b);
extern void func_ov002_02253370(int a,int b,int c);
extern char data_ov002_022cf09c[];
extern char data_ov002_022cf08c[];
typedef struct { unsigned id:13; unsigned flag:1; unsigned pad:8; unsigned attr:8; unsigned pad2:2; } Ent;
typedef struct { char pad[0x10]; unsigned count; char pad2[0x24c]; Ent entries[386]; } Side;
void func_ov002_0224b760(int player,int card) {
 int side=player&1;
 unsigned i=0;
 int offset=side*0x868;
 int id;
 Ent *p;
 Side *base;
 if (*(unsigned *)(data_ov002_022cf09c+offset)>i) {
  base=(Side *)data_ov002_022cf08c+side;
  p=base->entries;
  do {
   id=p->id;
   if (func_0202e1e0(id)!=0 && func_0202b92c(id)<=0x7d0 && func_0202b824(id)==func_0202b824(card) && func_ov002_021ca360(player,id)!=0) {
    if (func_ov002_021b3ef8(player,11,0x12a1,p->attr*2+p->flag)==0) {
     func_ov002_02253370(player,13,i);
    }
   }
   i++;
   p++;
  } while(i<base->count);
 }
}


typedef unsigned short u16;
typedef struct Card {
 u16 id;
 u16 side:1; u16 index:5; u16 unused:10;
 u16 flag0:2; u16 disabled:1; u16 flags:13;
} Card;
extern char data_ov002_022ce1a8[], data_ov002_022d008c[], data_ov002_022d0d8c[];
extern int data_ov002_022cd664[];
struct Slot { unsigned int id:13; unsigned int rest:19; char pad[16]; };
struct Player { char pad[0x30]; struct Slot slots[5]; char tail[0x7d4]; };
extern struct Player data_ov002_022cf08c[];
extern int func_0202b0ac(int);
extern void func_ov002_021ae320(int,int);
extern int func_ov002_021ae3a4(int);
extern int func_ov002_021ae584(int);
extern void func_ov002_021af8f0(int,int,int,int);
extern int *func_ov002_021afa94(void);
extern unsigned int func_ov002_021afff0(unsigned int);
extern int func_ov002_021c8390(int,int);
extern int func_ov002_021ca1d8(int a);
/* Original calls these thunks with fewer arguments than their forwarding definitions. */
extern int func_ov002_021d8198();
extern int func_ov002_02257790(void *self, int (*fn)());
extern int func_ov002_021de318(int,int);
extern void func_ov002_021dea38(int,int);
extern int func_ov002_021df728(Card *,int,int);
extern int func_ov002_021e277c(int);
extern int func_ov002_02210b00(void *,int,int);
extern int func_ov002_022535a4(int,int,int);
extern int func_ov002_02253600(void *,int,int);
extern void func_ov002_02259274(int,int,int);
extern int func_ov002_0225930c(void);
extern void func_ov002_0226b13c(int,int,int,int);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
extern void func_ov002_0229cd4c(char *,int,int);
int func_ov002_02210bf8(Card *self) {
 char buf2[256],buf1[256],buf0[256];
 int i,sum;
 if(self->disabled) return 0;
 switch(*(int *)(data_ov002_022ce1a8+0x5a8)) {
 case 0x80:
  if(data_ov002_022cd664[self->side]==1) *(int *)(data_ov002_022d008c+0xd44)=func_ov002_021afff0(2);
  else func_ov002_021ae584(0x38);
  return 0x7f;
 case 0x7f:
  func_ov002_0226b13c(self->side,self->index,1,*(int *)(data_ov002_022d008c+0xd44));
  return 0x7e;
 case 0x7e:
  if(*(u16 *)(data_ov002_022d0d8c+0xb2)) {
   func_ov002_021de318((int)self,0x1f << ((1-self->side)*16));
   if(func_ov002_02253600(self->side,self->id,0)>0 && func_ov002_021ca1d8(self->side) && func_ov002_02257790(self,func_ov002_02210b00)) return 0x78;
  } else {
   sum=0;
   for(i=0;i<5;i++) {
    if(data_ov002_022cf08c[self->side & 1].slots[i].id) sum+=func_ov002_021c8390(self->side,i);
   }
   func_ov002_021de318((int)self,0x1f << (self->side*16));
   func_ov002_021df728(self,self->side,sum>>1);
  }
  return 10;
 case 0x78:
  if(data_ov002_022cd664[self->side]==1) *(int *)(data_ov002_022d008c+0xd44)=0;
  else {
   func_ov002_0229cd4c(buf1,0x39,func_0202b0ac(0xfc9));
   func_ov002_0229cd4c(buf2,(int)buf1,func_0202b0ac(0x146e));
   func_ov002_021ae3a4((int)buf2);
  }
  return 0x77;
 case 0x77:
  if(*(int *)(data_ov002_022d008c+0xd44)==0) return 10;
  func_ov002_0229cd4c(buf0,0x13,func_0202b0ac(0xfc9));
  func_ov002_021ae320(self->side,(int)buf0);
  func_ov002_02259274(self->side,1,(int)func_ov002_02210b00);
  return 0x6d;
 case 0x6d:
  if(func_ov002_0225930c()==0) return 0x77;
  func_ov002_021dea38(*(int *)(data_ov002_022d008c+0xd70),*(int *)(data_ov002_022d008c+0xd74)+*(int *)(data_ov002_022d008c+0xd78));
  return 0x64;
 case 0x64:
  func_ov002_021af8f0(self->side,6,self->id,0); return 0x63;
 case 0x63:
  func_ov002_0227acc8(self->side,func_ov002_021afa94(),1,1); return 0x61;
 case 0x61:
  if(func_ov002_022535a4(self->side,0x146e,0)<=0) return 10;
  func_ov002_021ae320(self->side,0x3c); return 0x60;
 case 0x60:
  func_ov002_021af8f0(self->side,6,0x146e,0); return 0x5f;
 case 0x5f:
  if(func_ov002_021d8198(self->side,func_ov002_021afa94())) func_ov002_021e277c(self->side);
  return 10;
 }
 return 0;
}



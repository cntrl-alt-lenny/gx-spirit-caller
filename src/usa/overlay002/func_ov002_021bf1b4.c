typedef unsigned int u32;
typedef unsigned short u16;
extern char data_ov002_022cf08c[], data_ov002_022cf0c2[], data_ov002_022cf0c4[], data_ov002_022cf0c8[], data_ov002_022cf0cc[];
extern unsigned int func_0202b824(int), func_0202b83c(int);
extern int func_0202e2bc(int), func_0202e3d8(int), func_0202e748(int), func_0202f184(int), func_0202f1c4(int), func_0202f548(int);
extern int func_ov002_021b9dec(int,int), func_ov002_021c19f0(int,int), func_ov002_021c1c6c(int,int);
extern int func_ov002_021b3dec(int,int,int), func_ov002_021b4040(int,int,int), func_ov002_021b3ef8(int,int,int,int), func_ov002_021b3414(int,int,int,int);
extern int func_ov002_021b306c(int,int,int), func_ov002_021b2fcc(int,int,int);
extern int func_ov002_021b34bc(int,int), func_ov002_021b30d8(int,int,int,int), func_ov002_021b8fc8(int,int);
/* Original calls supply two arguments to these four-parameter thunks. */
extern int func_ov002_021c8860(int player, int slot);
extern int func_ov002_021bbb78(int player, int attr);
extern int func_ov002_021c8400(int player, int slot);
extern int func_ov002_021bb82c(int player, int id);
extern int func_ov002_021bbae0(int,int,int), func_ov002_021bbb88(int,int,int), func_ov002_021bad9c(int,int,int);
extern int func_ov002_021b3160(int,int,int,int), func_ov002_021c8390(int,int), func_ov002_021bd0b8(int), func_ov002_021bbe70(int), func_ov002_021bd5e8(int);
extern int func_ov002_021bc08c(int,u16,u16);
struct Slot { unsigned int id:13; unsigned int rest:19; };
#define WORD(p) (*(u32 *)(p))
#define HALF(p) (*(u16 *)(p))
#define ACTIVE(f,h) ((h) & ~(((f)>>6)&1) & ~((((f)>>1)|((f)>>2))&1))
int func_ov002_021bf1b4(int a,int b,int c,int d,int mode) {
 int id1,id2,m1,m2,off1,idx1,off2,idx2,bit2,bit1;
 int i,count;
 char *p,*scan;
 int j;
 char *q,*base,*row,*half1,*half2;
 int k,l;
 id1=func_ov002_021b9dec(a,b);
 id2=func_ov002_021b9dec(c,d);
 m1=func_ov002_021c19f0(a,b);
 m2=func_ov002_021c1c6c(a,b);
 if(id2==0) return 0;
 if(func_ov002_021b3dec(a,11,0x15ff)) {
  if(!func_ov002_021b4040(1-a,11,0x15ff)) return 0;
  if(func_ov002_021b3ef8(c,d,0x15ff,0)) return 0;
 }
 idx1=b*20; off1=(a&1)*0x868;
 half1=data_ov002_022cf0c4+off1;
 if(ACTIVE(WORD(data_ov002_022cf0cc+off1+idx1),HALF(half1+idx1))) {
  switch(id1) {
  case 0x14fe: return 0;
  case 0x1505: case 0x1644: case 0x1958:
   if(!func_ov002_021b4040(a,b,0x1505)) return 0;
   if(func_ov002_021b3414(c,d,a,b)) return 0;
   break;
  case 0x1a4e:
   if(!func_ov002_021b4040(a,b,0x1505)) return 0;
   break;
  case 0x1a79:
   if(WORD(data_ov002_022cf0c8+off1+idx1)) {
    if(!func_ov002_021b4040(a,b,0x1505)) return 0;
    if(func_ov002_021b3414(c,d,a,b)) return 0;
   }
   break;
  }
 }
 if(func_ov002_021b306c(a,b,0x1561)) return 0;
 if(func_ov002_021b306c(a,b,0x1852)) return 0;
 if(func_ov002_021b3dec(a,11,0x1669)) return func_ov002_021b3dec(c,d,0x1669);
 bit1=m1&2;
 if(bit1<=0 && func_ov002_021b34bc(c,0x1318)>0) return func_ov002_021b2fcc(c,d,0x1318);
 bit2=m2&2;
 if(bit2<=0) {
  count=0; p=data_ov002_022cf08c+(c&1)*0x868+0x30;
  for(i=0;i<=4;i++) {
   if(((struct Slot *)p)->id && func_ov002_021b3dec(c,i,0x17fc)) {
    if(i==d) {count=0; break;}
    count++;
   }
   p+=20;
  }
  if(count) return 0;
  if(func_ov002_021b3dec(a,11,0x17fd)) return 0;
 }
 off2=(c&1)*0x868; row=data_ov002_022cf08c+off2;
 {
  scan=row+0x30;
  for(j=0;j<=4;j++) {
   if(j!=d && ((struct Slot *)scan)->id && func_ov002_021b30d8(c,j,0x15ea,c)) return 0;
   scan+=20;
  }
 }
 idx2=d*20; half2=data_ov002_022cf0c4+off2;
 if(ACTIVE(WORD(data_ov002_022cf0cc+off2+idx2),HALF(half2+idx2))) {
  switch(id2) {
  case 0x1753:
   if(func_ov002_021bbb78(c,13)) return 0;
   break;
  case 0x1744: case 0x1755: case 0x1756: case 0x1863:
   if(func_ov002_021bbae0(c,func_0202b824(id2),d)) return 0;
   break;
  case 0x179d: {
   base=(char *)((u32)data_ov002_022cf08c+off2); q=base+0x30;
   for(k=0;k<=4;k++) {
    if(((struct Slot *)q)->id && HALF(base+0x38) && func_ov002_021b8fc8(c,k) && func_ov002_021c8400(c,k)<=3) return 0;
    q+=20; base+=20;
   }
   break;
  }
  case 0x1b7e:
   if(func_ov002_021bbb88(c,func_0202b83c(id2),d)) return 0;
   break;
  }
 }
 if(HALF(half2+idx2)) {
  if(func_ov002_021c8860(c,d)==10 && func_ov002_021bad9c(c,0x1703,-1)) return 0;
  if(func_0202e748(id2) && id2!=0x160f && func_ov002_021bad9c(c,0x160f,-1)) return 0;
  if(func_0202e3d8(id2) && id2!=0x168c && func_ov002_021bad9c(c,0x168c,-1)) return 0;
  if(func_0202f184(id2) && id2!=0x18a0 && func_ov002_021bad9c(c,0x18a0,-1)) return 0;
  if(func_ov002_021b3160(c,d,0x1980,1-a) && bit2<=0 && func_ov002_021c8390(a,b)>=0x76c) return 0;
  if(func_0202f548(id2) && func_ov002_021bad9c(c,0x1aeb,-1)) return 0;
 }
 if(mode) {
  if(ACTIVE(WORD(data_ov002_022cf0cc+off1+idx1),HALF(half1+idx1))) {
   switch(id1) {
   case 0x127d: case 0x127e: case 0x127f: case 0x12a5: case 0x154a:
    if(func_ov002_021bd0b8(c)) {
     if(!HALF(half2+idx2) || !func_0202e2bc(((struct Slot *)(row+idx2+0x30))->id)) return 0;
    }
    break;
   }
  }
  if(ACTIVE(WORD(data_ov002_022cf0cc+off2+idx2),HALF(half2+idx2))) {
   switch(id2) {
   case 0x1399: if(func_ov002_021bbe70(c)>1) return 0; break;
   case 0x13cd: if(func_ov002_021bd5e8(0x10f4)) return 0; break;
   case 0x164e: return 0;
   case 0x18b6: if(func_ov002_021bc08c(c,0,1)) return 0; break;
   }
  }
  if(HALF(half2+idx2)) {
   switch(func_ov002_021c8860(c,d)) {
   case 18: if(func_ov002_021bad9c(c,0x16ed,d)) return 0; break;
   case 15: if(func_ov002_021bad9c(c,0x14c6,d)) return 0; break;
   case 19: if(id2!=0x1a2f && func_ov002_021bad9c(c,0x1a2f,d)) return 0; break;
   }
   if(id2!=0x1a1e && func_0202f1c4(id2) && func_ov002_021bad9c(c,0x1a1e,d)) return 0;
   if(id2!=0x1a56 && func_ov002_021bad9c(c,0x1a56,d)) return 0;
  }
  if(bit1<=0 && func_ov002_021bad9c(c,0x1777,-1) && func_ov002_021bb82c(c,0x1770)) {
   if(!HALF(half2+idx2)) return 0;
   if(id2!=0x1770) return 0;
  }
  if(func_ov002_021bad9c(c,0x18b1,-1) && !HALF(half2+idx2) && HALF(data_ov002_022cf0c2+off2+idx2)) return 0;
  {
   for(l=0;l<5;l++) {
    if(l!=d && func_ov002_021b9dec(c,l)==0x19a4) {
     u32 f=WORD(row+0x40);
     if(ACTIVE(f,HALF(row+0x38)) && HALF(row+0x36)) return 0;
    }
    row+=20;
   }
  }
  if(bit2<=0 && func_ov002_021b3dec(a,11,0x14d4) && !HALF(half2+idx2)) return 0;
 }
 return 1;
}
typedef unsigned int u32;
typedef unsigned short u16;
union Card {
 /* Extract the low 13 bits into a short for func_0202b9b0. */
 struct { u32 raw:32; } packed;
 struct { u32 id:13; u32 side:1; u32 slot:5; u32 rest:3; u32 kind:8; u32 tail:2; } bits;
};
struct Player { int pad[3]; unsigned count; char pad2[272]; union Card cards[256]; char tail[840]; };
struct Count { unsigned count; char pad[2148]; };
struct State { char pad[12]; int count; char pad2[1024]; u16 types[256]; };
struct Duel { char pad[3308]; int side; char pad2[8]; unsigned phase; };
extern struct State data_ov002_022cdc78;
extern union Card data_ov002_022cdc88[];
extern struct Player data_ov002_022cf16c[];
extern struct Count data_ov002_022cf178[];
extern struct Duel data_ov002_022d016c;
extern struct { char pad[16]; int value; } data_ov002_022cd524;
extern unsigned int func_0202b8c0(int id);
extern int func_0202b8f0(int id);
extern int func_0202b920(int id);
extern unsigned short func_0202b9b0(unsigned short key);
extern int func_0202e234(int x);
extern unsigned int func_ov002_021b00d0(unsigned int x);
extern int func_ov002_021b3ecc(int,int,int);
extern int func_ov002_021bae7c(int,int,int);
extern int func_ov002_021bb068(int);
extern int func_ov002_021bbeac(int);
extern int func_ov002_021bbf50(int);
extern int func_ov002_021bc22c(u32,u32);
extern int func_ov002_021bd364(int,int);
extern int func_ov002_021be2d8(int,int,int);
extern int func_ov002_021c3008(int,int);
extern int func_ov002_021c3ae4(int,int);
extern int func_ov002_021c3c50(int,int);
extern void func_ov002_0227af30(int,int,int *);
extern int func_ov002_0227e76c(int);
extern int func_ov002_0227e784(int);
extern int func_ov002_0227e7e8(void *);
extern int func_ov002_0227e88c(int);
extern int func_ov002_0227e9d4(int);
extern int func_ov002_0227ecb4(u32);
extern int func_ov002_0227edc4(u32,u32);
extern int func_ov002_0227ee34(int,int);
extern int func_ov002_022815a4(int,int);
extern int func_ov002_02281920(int,int);
extern int func_ov002_02281994(void *,int);
int func_ov002_0227f03c(void *self, int card) {
 int player=(int)self;
 int count=data_ov002_022cdc78.count;
 union Card *q;
 int k;
 int result, i, value, best, index, stat, defense, found;
 int id;
 union Card *p;
 int out[11];
 if(count==0) return -1;
 if(func_ov002_02281920(player,0xfbb)) {
  if(func_ov002_02281920(player,0x1645) && (card==0x1315 || card==0x1342)) {
   if((result=func_ov002_0227e784(0xfb7))>=0) return result;
   if((result=func_ov002_0227e784(0xfb8))>=0) return result;
   if((result=func_ov002_0227e784(0xfb9))>=0) return result;
   if((result=func_ov002_0227e784(0xfba))>=0) return result;
   if((result=func_ov002_0227e784(0xfbb))>=0) return result;
  }
  switch(card) {
  case 0xfd6: case 0x11e4: case 0x1359: case 0x1796:
   if((result=func_ov002_0227e784(0xfb7))>=0) return result;
   if((result=func_ov002_0227e784(0xfb8))>=0) return result;
   if((result=func_ov002_0227e784(0xfb9))>=0) return result;
   if((result=func_ov002_0227e784(0xfba))>=0) return result;
   if((result=func_ov002_0227e784(0xfbb))>=0) return result;
   break;
  case 0x132f:
   if((result=func_ov002_0227e784(0xfb8))>=0) return result;
   if((result=func_ov002_0227e784(0xfb9))>=0) return result;
   if((result=func_ov002_0227e784(0xfba))>=0) return result;
   return func_ov002_0227ecb4(0xfbb);
  case 0x12ea: case 0x133b: case 0x1366: case 0x137d:
   if((result=func_ov002_0227edc4(player,0xfd6))>=0) return result;
   if((result=func_ov002_0227edc4(player,0x11e4))>=0) return result;
   break;
  case 0x1315: case 0x1342:
   if((result=func_ov002_0227edc4(player,0xfd6))>=0) return result;
   if((result=func_ov002_0227edc4(player,0x11e4))>=0) return result;
   return func_ov002_0227ecb4(0xfbb);
  }
 }
 switch(card) {
 case 0xfd6: {
  if((result=func_ov002_0227edc4(player,0x19a3))>=0) return result;
  break;
 }
 case 0x12ea: case 0x1366: case 0x137d: {
  if(data_ov002_022d016c.side==player && data_ov002_022d016c.phase<=3 && func_ov002_021bbf50(1-player)==0) {
   if((result=func_ov002_0227edc4(player,0x1388))>=0) return result;
  } break;
 }
 case 0x1365: {
  if((result=func_ov002_0227edc4(player,0x11d8))>=0) return result;
  if((result=func_ov002_0227edc4(player,0xfd6))>=0) return result;
  if((result=func_ov002_0227edc4(player,0x11e4))>=0) return result;
  if((result=func_ov002_0227edc4(player,0x1331))>=0) return result;
  break;
 }
 case 0x1379: case 0x1515: {
  for(k=count-1;k>=0;k--) {
   if(func_ov002_0227e76c(k)==0 && data_ov002_022cd524.value==data_ov002_022cdc88[k].bits.kind*2+data_ov002_022cdc88[k].bits.side) return k;
  }
 }
 /* Fall through to the ordinary search. */
 case 0x100c: case 0x1152: case 0x1638: {
  for(k=0;k<count;k++) {
   if(func_ov002_0227e76c(k)==0) {
    if(func_ov002_022815a4(data_ov002_022cdc88[k].bits.id,0)) return k;
    stat=(u16)(data_ov002_022cdc88[k].packed.raw << 3) >> 3;
    if((int)func_0202b9b0(stat)<3) return k;
   }
  } break;
 }
 case 0x1466: case 0x1483: case 0x1484: case 0x1485: case 0x1486: case 0x1487: case 0x1490: { int i; int value; int best; int index;
  best=-1; index=-1;
  for(i=0;i<count;i++) {
   if(func_ov002_0227e76c(i)==0) {
    id=data_ov002_022cdc88[i].bits.id;
    stat=func_0202b8f0(id);
    if(stat>func_0202b920(id)) value=func_0202b8f0(id); else value=func_0202b920(id);
    if(best<0 || value<best) { best=value; index=i; }
   }
  } return index;
 }
 case 0x12f9: {
  if(func_ov002_02281920(player,0x16ca)||func_ov002_02281920(player,0x19f5)||func_ov002_02281920(player,0x1712)||func_ov002_02281920(player,0x17be)) {
   for(k=0;k<count;k++) if(func_ov002_0227e76c(k)==0 && player==data_ov002_022cdc88[k].bits.side && func_0202e234(data_ov002_022cdc88[k].bits.id)) return k;
  }
  for(k=0;k<count;k++) if(func_ov002_0227e76c(k)==0 && 1-player!=data_ov002_022cdc88[k].bits.side) break;
  count=k;
  if(k==0) return -1;
  break;
 }
 case 0x133b: {
  if(func_ov002_021bb068(0x135d)==0) {
   for(k=0;k<count;k++) if(func_ov002_0227e76c(k)==0 && card==data_ov002_022cdc88[k].bits.id) return k;
  } break;
 }
 case 0x10e4: {
  if((result=func_ov002_0227e784(0xfe5))>=0) return result;
  if((result=func_ov002_0227e784(0x1477))>=0) return result;
  break;
 }
 case 0x132f: case 0x13ed: { int i;
  do { i=func_ov002_021b00d0(count); } while(func_ov002_0227e76c(i));
  return i;
 }
 case 0x170c: { int found;
  found=0;
  k=0;
  if(k<data_ov002_022cf178[player&1].count) do {
   if(func_0202b8c0(data_ov002_022cf16c[player&1].cards[k].bits.id)==6) {found=1;break;}
  } while(++k<data_ov002_022cf16c[player&1].count);
  if(!found) for(k=0;k<count;k++) if(func_0202b8c0(data_ov002_022cdc88[k].bits.id)==6) return k;
  break;
 }
 case 0x114a: {
  if(func_ov002_02281994(self,0x1409)) {
   if((result=func_ov002_0227edc4(player,0x18fc))>=0) return result;
   if((result=func_ov002_0227edc4(player,0x18fd))>=0) return result;
  } else if(func_ov002_021bbf50(1-player)) {
   if((result=func_ov002_0227edc4(player,0x18fc))>=0) return result;
  } else if(func_ov002_021bc22c(1-player,1)) {
   if((result=func_ov002_0227edc4(player,0x18fd))>=0) return result;
  } break;
 }
 case 0x1590: {
  if((result=func_ov002_0227edc4(player,0x1468))>=0) return result;
  if((result=func_ov002_0227edc4(player,0x14f0))>=0) return result;
  break;
 }
 case 0x1445: case 0x159c: {
  if((result=func_ov002_0227edc4(player,0x1386))>=0) return result;
  if((result=func_ov002_0227edc4(player,0x1387))>=0) return result;
  if((result=func_ov002_0227edc4(player,0x1388))>=0) return result;
  if((result=func_ov002_0227edc4(player,0x16cb))>=0) return result;
  if((result=func_ov002_0227edc4(player,0x16e4))>=0) return result;
  if((result=func_ov002_0227edc4(player,0x169c))>=0) return result;
  if((result=func_ov002_0227e7e8(self))>=0) return result;
  break;
 }
 case 0x1562: {
  if(func_ov002_02281920(player,0x12be)) {
   if(func_ov002_02281994(self,0x12be)==0) {
    if((result=func_ov002_0227edc4(player,0x12be))>=0) return result;
   }
  } else { if((result=func_ov002_0227edc4(player,0x1562))>=0) return result; }
  break;
 }
 case 0x1474: {
  if((result=func_ov002_0227e784(0xfb7))>=0) return result;
  if((result=func_ov002_0227e784(0xfb8))>=0) return result;
  if((result=func_ov002_0227e784(0xfb9))>=0) return result;
  if((result=func_ov002_0227e784(0xfba))>=0) return result;
  if(func_ov002_02281920(player,0x1645)) {if((result=func_ov002_0227e784(0xfbb))>=0) return result;}
  if((result=func_ov002_0227e784(0x19cb))>=0) return result;
  if((result=func_ov002_0227e784(0x16f9))>=0) return result;
  if((result=func_ov002_0227e784(0x197f))>=0) return result;
  if((result=func_ov002_0227e784(0x19fd))>=0) return result;
  if((result=func_ov002_0227e784(0x1a61))>=0) return result;
  if((result=func_ov002_0227e784(0x19fe))>=0) return result;
  if((result=func_ov002_0227e784(0xfbe))>=0) return result;
  if((result=func_ov002_0227e784(0x18c5))>=0) return result;
  break;
 }
 case 0x18cc: {
  if(func_ov002_021bae7c(player,0x1357,-1)==0) {if((result=func_ov002_0227e784(0x18c3))>=0) return result;} break;
 }
 case 0x1612: {
  if(func_ov002_021bd364(player,0x16)) {if((result=func_ov002_0227e784(0x1152))>=0) return result;} break;
 }
 case 0x191f: {
  if(func_ov002_02281994(self,0x179c)==0) {if((result=func_ov002_0227e784(0x179c))>=0) return result;} break;
 }
 case 0x18da: {
  if((result=func_ov002_0227e784(0x152e))>=0) return result;
  break;
 }
 case 0x1333: case 0x1335: case 0x133c: case 0x133e: case 0x133f: case 0x1342:
 case 0x152f: case 0x17e5: case 0x17e6: case 0x18f4: case 0x1939: { int found;
  if(data_ov002_022d016c.side!=player) {
   found=0;
   for(k=0;k<5;k++) if(func_ov002_021be2d8(1-player,k,1)) found++;
   if(found==0) {
    if(func_ov002_021c3ae4(player,0xff8)) {if((result=func_ov002_0227e784(0x17dd))>=0) return result;}
    if((result=func_ov002_0227e784(0x17d9))>=0) return result;
    if((result=func_ov002_0227e784(0x12ac))>=0) return result;
    if((result=func_ov002_0227e784(0x1439))>=0) return result;
    if(func_ov002_02281994(self,0x19bc) && func_ov002_02281994(self,0x1870)==0) {
     if((result=func_ov002_0227e784(0x1870))>=0) return result;
    }
    if((result=func_ov002_0227e784(0x19bc))>=0) return result;
    if(func_ov002_021c3c50(player,7)) {
     if((result=func_ov002_0227e784(0x17e8))>=0) return result;
     if((result=func_ov002_0227e784(0x1873))>=0) return result;
     if((result=func_ov002_0227e784(0x1874))>=0) return result;
    }
   }
  } break;
 }
 case 0x1362: case 0x14ee: case 0x1522: case 0x1531: case 0x166b: case 0x1746: { u16 id;
  k=0;
  if(k<count){
   p=data_ov002_022cdc88;
   do {
    if(func_ov002_0227e76c(k)==0) {
     id=(u16)(p->packed.raw << 3) >> 3;
     if((int)func_0202b9b0(id)>=3 && func_ov002_022815a4(id,0)==0) return k;
    }
    p++;
   } while(++k<count);
  } break;
 }
 case 0x1811: {
  if(func_ov002_021b3ecc(player,11,0x1811)==0) {
   if((result=func_ov002_0227e784(0x1a7e))>=0) return result;
   if((result=func_ov002_0227e784(0x1a7f))>=0) return result;
   if((result=func_ov002_0227edc4(player,0x19a5))>=0) return result;
   if((result=func_ov002_0227edc4(player,0x19a4))>=0) return result;
   if((result=func_ov002_0227edc4(player,0x19a3))>=0) return result;
  }
  if((result=func_ov002_0227e88c(player))>=0) return result;
  if((result=func_ov002_0227e7e8(self))>=0) return result;
  break;
 }
 case 0x14d0: case 0x14d2: case 0x1845: case 0x18f7: case 0x1a10: case 0x1a80: {
  if((result=func_ov002_0227edc4(player,0x18f6))>=0) return result;
  if(data_ov002_022cf178[player&1].count+func_ov002_021bbeac(player)<=1u) {
   if((result=func_ov002_0227e784(0x18f9))>=0) return result;
  }
  if(func_ov002_021c3008(player,0x197f)) {
   if((result=func_ov002_0227e784(0x194d))>=0) return result;
   if((result=func_ov002_0227e784(0x19fd))>=0) return result;
  }
  if(func_ov002_02281994(self,0x12e5)==0) {if((result=func_ov002_0227e784(0x1a80))>=0) return result;}
  if((result=func_ov002_0227e9d4(player))>=0) return result;
  if((result=func_ov002_0227e784(0x1a80))>=0) return result;
  break;
 }
 case 0x1a7e: case 0x1a7f: {
  if(func_ov002_021bd364(player,1)) {if((result=func_ov002_0227e784(0x1ab1))>=0) return result;}
  if((result=func_ov002_0227e784(0x1a4e))>=0) return result;
  break;
 }
 }
 i=0;
 result=0;
 if(result<count) {
  q=data_ov002_022cdc88;
  do {
   if(func_ov002_0227e76c(result)==0 && func_0202e234(q->bits.id)) {i=1;break;}
   q++;
  } while(++result<count);
 }
 if(!i) {
  if((result=func_ov002_0227e7e8(self))>=0) return result;
 } else {
  /* First compare each candidate with the opposing field. */
  defense=0; index=-1; best=0;
  found=0;
  if(card==0x1366 || card==0x137d || card==0x15e6) found=1;
  if(!found) {
   stat=0;
   for(i=0;i<5;i++) {
    func_ov002_0227af30(1-player,i,out);
    if(stat<out[5]) stat=out[5];
    if(defense<out[6]) defense=out[6];
   }
   i=0;
   if(i<count) {
    p=data_ov002_022cdc88;
    do {
     if(func_ov002_0227e76c(i)==0 && func_ov002_0227ee34(card,i)==0) {
      id=p->bits.id;
      value=func_0202b8f0(id);
      if(value>func_0202b920(id)) value=func_0202b8f0(id); else value=func_0202b920(id);
      if(best<value) {
       if(stat<=func_0202b8f0(id) || defense<func_0202b8f0(id) || stat<=func_0202b920(id)) {
        best=value; index=i;
       }
      }
     }
     p++;
    } while(++i<count);
   }
   if(index>-1) return index;
  }
  /* In this pass best holds the selected slot and index holds its score. */
  best=-1; index=0;
  for(i=0;i<count;i++) {
   if(func_ov002_0227e76c(i)==0 && func_ov002_0227ee34(card,i)==0) {
    value=func_0202b8f0(data_ov002_022cdc88[i].bits.id)*4;
    switch(data_ov002_022cdc78.types[i]) {case 13: value+=2;break;case 14:value++;break;}
    if(index<value) {index=value;best=i;}
   }
  }
  if(best>-1) return best;
 }
 /* Pick uniformly from the remaining eligible slots. */
 k=0;
 for(i=0;i<count;i++) if(func_ov002_0227e76c(i)==0) k++;
 if(k==0) return -1;
 value=func_ov002_021b00d0(k);
 for(i=0;i<count;i++) if(func_ov002_0227e76c(i)==0) {if(value--==0) break;}
 return i;
}

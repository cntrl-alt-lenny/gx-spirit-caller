typedef unsigned int u32;
typedef unsigned short u16;
struct Card { u32 id:13; u32 side:1; u32 slot:5; u32 rest:3; u32 kind:8; u32 tail:2; };
struct Player { int pad[3]; unsigned count; char pad2[272]; struct Card cards[256]; char tail[840]; };
struct Count { unsigned count; char pad[2148]; };
struct State { char pad[12]; int count; char pad2[1024]; u16 types[256]; };
struct Duel { char pad[3308]; int side; char pad2[8]; unsigned phase; };
extern struct State data_ov002_022cdb98;
extern struct Card data_ov002_022cdba8[];
extern struct Player data_ov002_022cf08c[];
extern struct Count data_ov002_022cf098[];
extern struct Duel data_ov002_022d008c;
extern struct { char pad[16]; int value; } data_ov002_022cd444;
extern unsigned int func_0202b86c(int id);
extern int func_0202b89c(int id);
extern int func_0202b8cc(int id);
extern int func_0202b95c(int id);
extern int func_0202e1e0(int x);
extern unsigned int func_ov002_021afff0(unsigned int x);
extern int func_ov002_021b3dec(int,int,int);
extern int func_ov002_021bad9c(int,int,int);
extern int func_ov002_021baf88(int);
extern int func_ov002_021bbdcc(int);
extern int func_ov002_021bbe70(int);
extern int func_ov002_021bc14c(u32,u32);
extern int func_ov002_021bd284(int,int);
extern int func_ov002_021be1f8(int,int,int);
extern int func_ov002_021c2f28(int,int);
extern int func_ov002_021c3a04(int,int);
extern int func_ov002_021c3b70(int,int);
extern void func_ov002_0227ae40(int,int,int *);
extern int func_ov002_0227e65c(int);
extern int func_ov002_0227e674(int);
extern int func_ov002_0227e6d8(int player);
extern int func_ov002_0227e77c(int);
extern int func_ov002_0227e8c4(int);
extern int func_ov002_0227eba4(u32);
extern int func_ov002_0227ecb4(u32,u32);
extern int func_ov002_0227ed24(int,int);
extern int func_ov002_02281494(int,int);
extern int func_ov002_02281810(int,int);
extern int func_ov002_02281884(int player, int id);
/* The callers pass a third argument, which this function does not read. */
int func_ov002_0227ef2c(int player, int card, int unused) {
 int count=data_ov002_022cdb98.count;
 struct Card *q;
 int k;
 int result, i, value, best, index, stat, defense, found;
 int id;
 struct Card *p;
 int out[11];
 if(count==0) return -1;
 if(func_ov002_02281810(player,0xfbb)) {
  if(func_ov002_02281810(player,0x1645) && (card==0x1315 || card==0x1342)) {
   if((result=func_ov002_0227e674(0xfb7))>=0) return result;
   if((result=func_ov002_0227e674(0xfb8))>=0) return result;
   if((result=func_ov002_0227e674(0xfb9))>=0) return result;
   if((result=func_ov002_0227e674(0xfba))>=0) return result;
   if((result=func_ov002_0227e674(0xfbb))>=0) return result;
  }
  switch(card) {
  case 0xfd6: case 0x11e4: case 0x1359: case 0x1796:
   if((result=func_ov002_0227e674(0xfb7))>=0) return result;
   if((result=func_ov002_0227e674(0xfb8))>=0) return result;
   if((result=func_ov002_0227e674(0xfb9))>=0) return result;
   if((result=func_ov002_0227e674(0xfba))>=0) return result;
   if((result=func_ov002_0227e674(0xfbb))>=0) return result;
   break;
  case 0x132f:
   if((result=func_ov002_0227e674(0xfb8))>=0) return result;
   if((result=func_ov002_0227e674(0xfb9))>=0) return result;
   if((result=func_ov002_0227e674(0xfba))>=0) return result;
   return func_ov002_0227eba4(0xfbb);
  case 0x12ea: case 0x133b: case 0x1366: case 0x137d:
   if((result=func_ov002_0227ecb4(player,0xfd6))>=0) return result;
   if((result=func_ov002_0227ecb4(player,0x11e4))>=0) return result;
   break;
  case 0x1315: case 0x1342:
   if((result=func_ov002_0227ecb4(player,0xfd6))>=0) return result;
   if((result=func_ov002_0227ecb4(player,0x11e4))>=0) return result;
   return func_ov002_0227eba4(0xfbb);
  }
 }
 switch(card) {
 case 0xfd6: {
  if((result=func_ov002_0227ecb4(player,0x19a3))>=0) return result;
  break;
 }
 case 0x12ea: case 0x1366: case 0x137d: {
  if(data_ov002_022d008c.side==player && data_ov002_022d008c.phase<=3 && func_ov002_021bbe70(1-player)==0) {
   if((result=func_ov002_0227ecb4(player,0x1388))>=0) return result;
  } break;
 }
 case 0x1365: {
  if((result=func_ov002_0227ecb4(player,0x11d8))>=0) return result;
  if((result=func_ov002_0227ecb4(player,0xfd6))>=0) return result;
  if((result=func_ov002_0227ecb4(player,0x11e4))>=0) return result;
  if((result=func_ov002_0227ecb4(player,0x1331))>=0) return result;
  break;
 }
 case 0x1379: case 0x1515: {
  for(k=count-1;k>=0;k--) {
   if(func_ov002_0227e65c(k)==0 && data_ov002_022cd444.value==data_ov002_022cdba8[k].kind*2+data_ov002_022cdba8[k].side) return k;
  }
 }
 /* Fall through to the ordinary search. */
 case 0x100c: case 0x1152: case 0x1638: {
  for(k=0;k<count;k++) {
   if(func_ov002_0227e65c(k)==0) {
    if(func_ov002_02281494(data_ov002_022cdba8[k].id,0)) return k;
    stat=data_ov002_022cdba8[k].id;
    if(func_0202b95c(stat)<3) return k;
   }
  } break;
 }
 case 0x1466: case 0x1483: case 0x1484: case 0x1485: case 0x1486: case 0x1487: case 0x1490: { int i; int value; int best; int index;
  best=-1; index=-1;
  for(i=0;i<count;i++) {
   if(func_ov002_0227e65c(i)==0) {
    id=data_ov002_022cdba8[i].id;
    stat=func_0202b89c(id);
    if(stat>func_0202b8cc(id)) value=func_0202b89c(id); else value=func_0202b8cc(id);
    if(best<0 || value<best) { best=value; index=i; }
   }
  } return index;
 }
 case 0x12f9: {
  if(func_ov002_02281810(player,0x16ca)||func_ov002_02281810(player,0x19f5)||func_ov002_02281810(player,0x1712)||func_ov002_02281810(player,0x17be)) {
   for(k=0;k<count;k++) if(func_ov002_0227e65c(k)==0 && player==data_ov002_022cdba8[k].side && func_0202e1e0(data_ov002_022cdba8[k].id)) return k;
  }
  for(k=0;k<count;k++) if(func_ov002_0227e65c(k)==0 && 1-player!=data_ov002_022cdba8[k].side) break;
  count=k;
  if(k==0) return -1;
  break;
 }
 case 0x133b: {
  if(func_ov002_021baf88(0x135d)==0) {
   for(k=0;k<count;k++) if(func_ov002_0227e65c(k)==0 && card==data_ov002_022cdba8[k].id) return k;
  } break;
 }
 case 0x10e4: {
  if((result=func_ov002_0227e674(0xfe5))>=0) return result;
  if((result=func_ov002_0227e674(0x1477))>=0) return result;
  break;
 }
 case 0x132f: case 0x13ed: { int i;
  do { i=func_ov002_021afff0(count); } while(func_ov002_0227e65c(i));
  return i;
 }
 case 0x170c: { int found;
  found=0;
  k=0;
  if(k<data_ov002_022cf098[player&1].count) do {
   if(func_0202b86c(data_ov002_022cf08c[player&1].cards[k].id)==6) {found=1;break;}
  } while(++k<data_ov002_022cf08c[player&1].count);
  if(!found) for(k=0;k<count;k++) if(func_0202b86c(data_ov002_022cdba8[k].id)==6) return k;
  break;
 }
 case 0x114a: {
  if(func_ov002_02281884(player,0x1409)) {
   if((result=func_ov002_0227ecb4(player,0x18fc))>=0) return result;
   if((result=func_ov002_0227ecb4(player,0x18fd))>=0) return result;
  } else if(func_ov002_021bbe70(1-player)) {
   if((result=func_ov002_0227ecb4(player,0x18fc))>=0) return result;
  } else if(func_ov002_021bc14c(1-player,1)) {
   if((result=func_ov002_0227ecb4(player,0x18fd))>=0) return result;
  } break;
 }
 case 0x1590: {
  if((result=func_ov002_0227ecb4(player,0x1468))>=0) return result;
  if((result=func_ov002_0227ecb4(player,0x14f0))>=0) return result;
  break;
 }
 case 0x1445: case 0x159c: {
  if((result=func_ov002_0227ecb4(player,0x1386))>=0) return result;
  if((result=func_ov002_0227ecb4(player,0x1387))>=0) return result;
  if((result=func_ov002_0227ecb4(player,0x1388))>=0) return result;
  if((result=func_ov002_0227ecb4(player,0x16cb))>=0) return result;
  if((result=func_ov002_0227ecb4(player,0x16e4))>=0) return result;
  if((result=func_ov002_0227ecb4(player,0x169c))>=0) return result;
  if((result=func_ov002_0227e6d8(player))>=0) return result;
  break;
 }
 case 0x1562: {
  if(func_ov002_02281810(player,0x12be)) {
   if(func_ov002_02281884(player,0x12be)==0) {
    if((result=func_ov002_0227ecb4(player,0x12be))>=0) return result;
   }
  } else { if((result=func_ov002_0227ecb4(player,0x1562))>=0) return result; }
  break;
 }
 case 0x1474: {
  if((result=func_ov002_0227e674(0xfb7))>=0) return result;
  if((result=func_ov002_0227e674(0xfb8))>=0) return result;
  if((result=func_ov002_0227e674(0xfb9))>=0) return result;
  if((result=func_ov002_0227e674(0xfba))>=0) return result;
  if(func_ov002_02281810(player,0x1645)) {if((result=func_ov002_0227e674(0xfbb))>=0) return result;}
  if((result=func_ov002_0227e674(0x19cb))>=0) return result;
  if((result=func_ov002_0227e674(0x16f9))>=0) return result;
  if((result=func_ov002_0227e674(0x197f))>=0) return result;
  if((result=func_ov002_0227e674(0x19fd))>=0) return result;
  if((result=func_ov002_0227e674(0x1a61))>=0) return result;
  if((result=func_ov002_0227e674(0x19fe))>=0) return result;
  if((result=func_ov002_0227e674(0xfbe))>=0) return result;
  if((result=func_ov002_0227e674(0x18c5))>=0) return result;
  break;
 }
 case 0x18cc: {
  if(func_ov002_021bad9c(player,0x1357,-1)==0) {if((result=func_ov002_0227e674(0x18c3))>=0) return result;} break;
 }
 case 0x1612: {
  if(func_ov002_021bd284(player,0x16)) {if((result=func_ov002_0227e674(0x1152))>=0) return result;} break;
 }
 case 0x191f: {
  if(func_ov002_02281884(player,0x179c)==0) {if((result=func_ov002_0227e674(0x179c))>=0) return result;} break;
 }
 case 0x18da: {
  if((result=func_ov002_0227e674(0x152e))>=0) return result;
  break;
 }
 case 0x1333: case 0x1335: case 0x133c: case 0x133e: case 0x133f: case 0x1342:
 case 0x152f: case 0x17e5: case 0x17e6: case 0x18f4: case 0x1939: {
  if(data_ov002_022d008c.side!=player) {
   found=0;
   for(k=0;k<5;k++) if(func_ov002_021be1f8(1-player,k,1)) found++;
   if(found==0) {
    if(func_ov002_021c3a04(player,0xff8)) {if((result=func_ov002_0227e674(0x17dd))>=0) return result;}
    if((result=func_ov002_0227e674(0x17d9))>=0) return result;
    if((result=func_ov002_0227e674(0x12ac))>=0) return result;
    if((result=func_ov002_0227e674(0x1439))>=0) return result;
    if(func_ov002_02281884(player,0x19bc) && func_ov002_02281884(player,0x1870)==0) {
     if((result=func_ov002_0227e674(0x1870))>=0) return result;
    }
    if((result=func_ov002_0227e674(0x19bc))>=0) return result;
    if(func_ov002_021c3b70(player,7)) {
     if((result=func_ov002_0227e674(0x17e8))>=0) return result;
     if((result=func_ov002_0227e674(0x1873))>=0) return result;
     if((result=func_ov002_0227e674(0x1874))>=0) return result;
    }
   }
  } break;
 }
 case 0x1362: case 0x14ee: case 0x1522: case 0x1531: case 0x166b: case 0x1746: {
  k=0;
  if(k<count){
   p=data_ov002_022cdba8;
   do {
    if(func_ov002_0227e65c(k)==0) {
     id=p->id;
     if(func_0202b95c(id)>=3 && func_ov002_02281494(id,0)==0) return k;
    }
    p++;
   } while(++k<count);
  } break;
 }
 case 0x1811: {
  if(func_ov002_021b3dec(player,11,0x1811)==0) {
   if((result=func_ov002_0227e674(0x1a7e))>=0) return result;
   if((result=func_ov002_0227e674(0x1a7f))>=0) return result;
   if((result=func_ov002_0227ecb4(player,0x19a5))>=0) return result;
   if((result=func_ov002_0227ecb4(player,0x19a4))>=0) return result;
   if((result=func_ov002_0227ecb4(player,0x19a3))>=0) return result;
  }
  if((result=func_ov002_0227e77c(player))>=0) return result;
  if((result=func_ov002_0227e6d8(player))>=0) return result;
  break;
 }
 case 0x14d0: case 0x14d2: case 0x1845: case 0x18f7: case 0x1a10: case 0x1a80: {
  if((result=func_ov002_0227ecb4(player,0x18f6))>=0) return result;
  if(data_ov002_022cf098[player&1].count+func_ov002_021bbdcc(player)<=1u) {
   if((result=func_ov002_0227e674(0x18f9))>=0) return result;
  }
  if(func_ov002_021c2f28(player,0x197f)) {
   if((result=func_ov002_0227e674(0x194d))>=0) return result;
   if((result=func_ov002_0227e674(0x19fd))>=0) return result;
  }
  if(func_ov002_02281884(player,0x12e5)==0) {if((result=func_ov002_0227e674(0x1a80))>=0) return result;}
  if((result=func_ov002_0227e8c4(player))>=0) return result;
  if((result=func_ov002_0227e674(0x1a80))>=0) return result;
  break;
 }
 case 0x1a7e: case 0x1a7f: {
  if(func_ov002_021bd284(player,1)) {if((result=func_ov002_0227e674(0x1ab1))>=0) return result;}
  if((result=func_ov002_0227e674(0x1a4e))>=0) return result;
  break;
 }
 }
 found=0;
 i=0;
 if(i<count) {
  q=data_ov002_022cdba8;
  do {
   if(func_ov002_0227e65c(i)==0 && func_0202e1e0(q->id)) {found=1;break;}
   q++;
  } while(++i<count);
 }
 if(!found) {
  if((result=func_ov002_0227e6d8(player))>=0) return result;
 } else {
  /* First compare each candidate with the opposing field. */
  defense=0; index=-1; best=0;
  found=0;
  if(card==0x1366 || card==0x137d || card==0x15e6) found=1;
  if(!found) {
   stat=0;
   for(i=0;i<5;i++) {
    func_ov002_0227ae40(1-player,i,out);
    if(stat<out[5]) stat=out[5];
    if(defense<out[6]) defense=out[6];
   }
   i=0;
   if(i<count) {
    p=data_ov002_022cdba8;
    do {
     if(func_ov002_0227e65c(i)==0 && func_ov002_0227ed24(card,i)==0) {
      id=p->id;
      value=func_0202b89c(id);
      if(value>func_0202b8cc(id)) value=func_0202b89c(id); else value=func_0202b8cc(id);
      if(best<value) {
       if(stat<=func_0202b89c(id) || defense<func_0202b89c(id) || stat<=func_0202b8cc(id)) {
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
   if(func_ov002_0227e65c(i)==0 && func_ov002_0227ed24(card,i)==0) {
    value=func_0202b89c(data_ov002_022cdba8[i].id)*4;
    switch(data_ov002_022cdb98.types[i]) {case 13: value+=2;break;case 14:value++;break;}
    if(index<value) {index=value;best=i;}
   }
  }
  if(best>-1) return best;
 }
 /* Pick uniformly from the remaining eligible slots. */
 k=0;
 for(i=0;i<count;i++) if(func_ov002_0227e65c(i)==0) k++;
 if(k==0) return -1;
 value=func_ov002_021afff0(k);
 for(i=0;i<count;i++) if(func_ov002_0227e65c(i)==0) {if(value--==0) break;}
 return i;
}

struct Slot {
 unsigned id:13, rest:19;
 unsigned short pad4, f6, f8, pad10;
 int f12;
 unsigned flags;
};
struct Player { char pad[48]; struct Slot cards[5]; char tail[2004]; };
struct Result { int kind, count, a, slot, b, score, c, value; };
extern struct Player data_ov002_022cf16c[];
extern char data_ov002_022cd524[], data_ov002_022cd71c[];
extern int func_ov002_021b3ecc(int arg0,int arg1,int arg2);
extern int func_ov002_021b9ecc(int,int);
extern int func_ov002_021bb068(int id);
extern int func_ov002_021bbf50(int arg0);
extern int func_ov002_021bc22c(unsigned int side,unsigned int id);
extern int func_ov002_021be2d8(int,int,int);
extern int func_ov002_021c0be4(int self,int idx);
extern int func_ov002_0227dce4(int val);
extern int func_ov002_022814f0(int id);
extern int func_ov002_02283908(int player,int source,int target);
extern int func_ov002_022848e0(int player,int idx,int arg,struct Result *out,int flag);
extern int func_ov002_0229cd70(void *a,void *b,int c);
int func_ov002_02284b3c(int player,int flag) {
 int slots[5];
 int count;
 int special=0;
 int i, j, k;
 unsigned int best, key;
 int bestidx, swap;
 int score, value;
 struct Slot *p;
 int idx;
 *(int *)(data_ov002_022cd524+0x1fc)=0;
 *(int *)(data_ov002_022cd524+0x1f8)=0;
 *(int *)(data_ov002_022cd524+0x210)=0;
 *(int *)(data_ov002_022cd524+0x214)=0;
 *(int *)(data_ov002_022cd524+0x208)=0;
 *(int *)(data_ov002_022cd524+0x20c)=0;
 count=0;
 for(i=0;i<5;i++) {
  if(!func_ov002_021be2d8(player,i,1)) continue;
  if(flag<0 && ((data_ov002_022cf16c[player&1].cards[i].flags>>22)&1)) {
   unsigned int f, active;
   int id;
   if(func_ov002_021b3ecc(player,11,0x15ff)) continue;
   if(func_ov002_021b3ecc(player,11,0x195b)) continue;
   f=data_ov002_022cf16c[player&1].cards[i].flags;
   active=data_ov002_022cf16c[player&1].cards[i].f8;
   active &= ~((f>>6)&1);
   if(active & ~(((f>>1)|(f>>2))&1)) {
    id=func_ov002_021b9ecc(player,i);
    if(func_ov002_0227dce4(id)) {
     switch(id) {
     case 0x1a79:
      if(data_ov002_022cf16c[player&1].cards[i].f12) continue;
      break;
     default:
      continue;
     }
    }
   }
  }
  slots[count]=i;
  count++;
 }
 if(!count) return 0;
 for(i=0;i<count-1;i++) {
  bestidx=i;
  best=0xffffffff;
  for(j=i;j<count;j++) {
   idx=slots[j];
   value=*(int *)(data_ov002_022cd524+player*0xdc+idx*0x2c+0x28);
   score=10;
   if(value>=0xffff) value=0xffff;
   if(!((data_ov002_022cf16c[player&1].cards[idx].flags>>6)&1)) {
    switch(func_ov002_021b9ecc(player,idx)) {
    case 0x1505:
    case 0x1644:
    case 0x186c:
    case 0x1958:
    case 0x19c1:
    case 0x1a4e:
     score-=5; break;
    case 0x13b1:
    case 0x147a:
    case 0x14d5:
    case 0x1520:
    case 0x1529:
    case 0x158f:
    case 0x1592:
    case 0x15dc:
    case 0x1641:
    case 0x164d:
    case 0x16c5:
    case 0x16cb:
    case 0x1704:
    case 0x170b:
    case 0x172a:
    case 0x172b:
    case 0x174a:
    case 0x174b:
    case 0x1791:
    case 0x1792:
    case 0x17c7:
    case 0x17c8:
    case 0x17d2:
    case 0x17d3:
    case 0x17d7:
    case 0x17d8:
    case 0x17da:
    case 0x17e3:
    case 0x1826:
    case 0x1861:
    case 0x18ae:
    case 0x18c8:
    case 0x193b:
    case 0x1943:
    case 0x194f:
    case 0x1987:
    case 0x19a4:
    case 0x19d3:
    case 0x19d4:
    case 0x19f8:
    case 0x1a23:
    case 0x1a93:
    case 0x1a95:
     if(func_ov002_021bbf50((1-player))) score-=2; break;
    case 0x1524:
    case 0x15e0:
    case 0x1752:
    case 0x17df:
    case 0x1823:
    case 0x1829:
    case 0x18f3:
    case 0x1963:
    case 0x19c2:
     { for(k=0,p=data_ov002_022cf16c[(1-player)&1].cards;k<5;p++,k++) { if(p->id && func_ov002_02283908(player,idx,k)) { score--; break; } } } break;
    case 0x1955:
     if(func_ov002_021bbf50((1-player))==2) { if(func_ov002_021bc22c((1-player),0)) score-=2; } break;
    case 0x147d:
     score--; break;
    case 0x11cd:
    case 0x128f:
    case 0x12a0:
    case 0x18a4:
     score++; break;
    }
   }
   if(func_ov002_021c0be4(player,idx)) { score-=3; value=0xffff-value; }
   key=(unsigned short)value | ((unsigned)(unsigned short)score<<16);
   if(key<best) { bestidx=j; best=key; }
  }
  swap=slots[i];slots[i]=slots[bestidx];slots[bestidx]=swap;
 }
 if(func_ov002_021bb068(0x1469)) special=1;
 {
  int a=0,b=0,c=0;
  {
   for(i=0;i<5;i++) {
    if(data_ov002_022cf16c[(1-player)&1].cards[i].id) {
     if(data_ov002_022cf16c[(1-player)&1].cards[i].f6) a++;
     else if(!func_ov002_022814f0(data_ov002_022cf16c[(1-player)&1].cards[i].id)) b++;
     else c++;
    }
   }
  }
  if(a && b==1 && c==0) special=1;
 }
 {
 struct Result tmp;
 for(i=0;i<count;i++) {
  if(func_ov002_022848e0(player,slots[i],1,&tmp,0)) {
   if(!*(int *)(data_ov002_022cd524+0x1fc) || tmp.value>*(int *)(data_ov002_022cd524+0x214)) {
    func_ov002_0229cd70(data_ov002_022cd71c,&tmp,0x20);
    if(!special) return 1;
   }
  }
 }
 }
 if(special && *(int *)(data_ov002_022cd524+0x1fc)) return 1;
 if(flag>0) {
  for(i=count-1;i>=0;i--) {
   struct Result fallback;
   if(func_ov002_022848e0(player,slots[i],1,&fallback,1)) {
    func_ov002_0229cd70(data_ov002_022cd71c,&fallback,0x20);
    return 1;
   }
  }
 }
 return 0;
}

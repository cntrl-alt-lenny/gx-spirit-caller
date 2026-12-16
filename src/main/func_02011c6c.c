typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 count, extraCount, specialCount; u16 cards[80]; u16 extra[15]; u16 special[31]; } Deck;
extern int data_020b4768;
/* Allocation uses a byte count and returns the allocated address. */
extern int *Task_PostLocked(int bytes, int alignment, int flags);
extern void Task_InvokeLocked(void *);
extern unsigned int func_0200974c(void);
extern unsigned int func_0202b0e0(int);
extern unsigned int func_0202b8a8(int);
/* This caller passes the entire 32-bit pool entry, as in func_ov002_0227e7e8. */
extern unsigned short func_0202b9b0(int key);
/* This caller supplies the card ID in r0 despite the existing void prototype. */
extern unsigned char func_0202b9ec(int);
extern int func_0202df78(int,int);
extern int func_0202e234(int);
extern int func_0202e2c8(int);
extern int func_0202e2f8(int);
/* Division helper returns quotient in r0 and remainder in r1. */
extern long long func_020b3870(int, int);
extern int func_020a991c(void);
extern void func_020a9950(void *);
void func_02011c6c(Deck *d, void *seed) {
 int outer, k;
 int total=data_020b4768;
 int low=0, normal=0, highPicked=0, normalPicked=0, monsterPicked=0, n=0;
 int *pool=Task_PostLocked(total*4,4,0);
 int used=0;
 u32 enabled=func_0200974c();
 u32 length,j;
 int i, card, index, limit;
 func_020a9950(seed);
 d->count=0; d->specialCount=0; d->extraCount=0;
 for(i=1;i<total;i++) {
  card=func_0202b0e0(i);
  if(func_0202e2f8(card)) continue;
  if(!func_0202b9ec(card)) continue;
  if(func_0202e2c8(card)) {
   if(d->specialCount<15) d->special[d->specialCount++]=card;
   else { index=(func_020a991c()*16)/32768; if(index<15) d->special[index]=card; }
  } else {
   if(!func_0202e234(card)) normal++;
   else if((int)func_0202b8a8(card)<5) low++;
   pool[n++]=card;
  }
 }
 while(d->count<40) {
  int card, copies;
  u32 q;
  int equivalent;
  index=(func_020a991c()*n)/32768;
  for(;;) {
   card=pool[index]; index=(int)(func_020b3870(index+1,n)>>32);
   copies=0;
   length=d->count;
   for(j=0;j<length;j++) copies+=(card==d->cards[j]);
   if(copies>=func_0202b9ec(card)) continue;
   limit=func_0202b9b0(card);
   if(limit==0 && enabled && !used) { used=1; d->cards[d->count++]=card; break; }
   if(copies>=limit) continue;
   equivalent=0;
   for(q=0;q<d->count;q++) equivalent+=func_0202df78(card,d->cards[q]);
   if(equivalent>=3) continue;
   if(low>=20 && normal>=20) {
    if((int)func_0202b8a8(card)>=5) {
     if(monsterPicked>=30 || highPicked>=4) continue;
     monsterPicked++; d->cards[d->count++]=card; highPicked++;
    } else if(func_0202e234(card)) {
     if(monsterPicked>=30) continue;
     monsterPicked++; d->cards[d->count++]=card;
    } else {
     if(normalPicked>=20) continue;
     normalPicked++; d->cards[d->count++]=card;
    }
   } else d->cards[d->count++]=card;
   break;
  }
 }
 for(outer=0;outer<15;outer++) {
  int copies;
  index=(func_020a991c()*n)/32768;
  for(k=0;k<n;k++) {
   card=pool[index]; index=(int)(func_020b3870(index+1,n)>>32);
   copies=0;
   for(j=0;j<d->count;j++) copies+=(card==d->cards[j]);
   for(j=0;j<d->extraCount;j++) copies+=(card==d->extra[j]);
   if(copies>=func_0202b9ec(card)) continue;
   limit=func_0202b9b0(card);
   if(limit==0 && enabled && !used) { used=1; d->extra[d->extraCount++]=card; break; }
   if(copies>=limit) continue;
   copies=0;
   for(j=0;j<d->count;j++) copies+=func_0202df78(card,d->cards[j]);
   for(j=0;j<d->extraCount;j++) copies+=func_0202df78(card,d->extra[j]);
   if(copies>=3) continue;
   d->extra[d->extraCount++]=card; break;
  }
 }
 Task_InvokeLocked(pool);
}

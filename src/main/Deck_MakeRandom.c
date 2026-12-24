typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { u32 count, extraCount, specialCount; u16 cards[80]; u16 extra[15]; u16 special[31]; } Deck;
extern int gCardTableLength;
/* Allocation uses a byte count and returns the allocated address. */
extern int *Task_PostLocked(int bytes, int alignment, int flags);
extern void Task_InvokeLocked(void *);
extern unsigned int Save_IsGameCleared(void);
extern unsigned int Card_GetId(int);
extern unsigned int Card_GetLevel(int);
extern int Card_GetDeckLimit(int id);
extern unsigned char Card_GetOwnedCount(int);
extern int Card_HasSameName(int,int);
extern int Card_IsMonster(int);
extern int Card_IsFusion(int);
extern int Card_IsToken(int);
extern int func_020a991c(void);
extern void func_020a9950(void *);
void Deck_MakeRandom(Deck *d, void *seed) {
 int outer, k;
 int total=gCardTableLength;
 int low=0, normal=0, highPicked=0, normalPicked=0, monsterPicked=0, n=0;
 int *pool=Task_PostLocked(total*4,4,0);
 int used=0;
 u32 enabled=Save_IsGameCleared();
 u32 length,j;
 int i, card, index, limit;
 func_020a9950(seed);
 d->count=0; d->specialCount=0; d->extraCount=0;
 for(i=1;i<total;i++) {
  card=Card_GetId(i);
  if(Card_IsToken(card)) continue;
  if(!Card_GetOwnedCount(card)) continue;
  if(Card_IsFusion(card)) {
   if(d->specialCount<15) d->special[d->specialCount++]=card;
   else { index=(func_020a991c()*16)/32768; if(index<15) d->special[index]=card; }
  } else {
   if(!Card_IsMonster(card)) normal++;
   else if((int)Card_GetLevel(card)<5) low++;
   pool[n++]=card;
  }
 }
 while(d->count<40) {
  int card, copies;
  u32 q;
  int equivalent;
  index=(func_020a991c()*n)/32768;
  for(;;) {
   card=pool[index]; index=(index+1) % n;
   copies=0;
   length=d->count;
   for(j=0;j<length;j++) copies+=(card==d->cards[j]);
   if(copies>=Card_GetOwnedCount(card)) continue;
   limit=Card_GetDeckLimit(card);
   if(limit==0 && enabled && !used) { used=1; d->cards[d->count++]=card; break; }
   if(copies>=limit) continue;
   equivalent=0;
   for(q=0;q<d->count;q++) equivalent+=Card_HasSameName(card,d->cards[q]);
   if(equivalent>=3) continue;
   if(low>=20 && normal>=20) {
    if((int)Card_GetLevel(card)>=5) {
     if(monsterPicked>=30 || highPicked>=4) continue;
     monsterPicked++; d->cards[d->count++]=card; highPicked++;
    } else if(Card_IsMonster(card)) {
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
   card=pool[index]; index=(index+1) % n;
   copies=0;
   for(j=0;j<d->count;j++) copies+=(card==d->cards[j]);
   for(j=0;j<d->extraCount;j++) copies+=(card==d->extra[j]);
   if(copies>=Card_GetOwnedCount(card)) continue;
   limit=Card_GetDeckLimit(card);
   if(limit==0 && enabled && !used) { used=1; d->extra[d->extraCount++]=card; break; }
   if(copies>=limit) continue;
   copies=0;
   for(j=0;j<d->count;j++) copies+=Card_HasSameName(card,d->cards[j]);
   for(j=0;j<d->extraCount;j++) copies+=Card_HasSameName(card,d->extra[j]);
   if(copies>=3) continue;
   d->extra[d->extraCount++]=card; break;
  }
 }
 Task_InvokeLocked(pool);
}

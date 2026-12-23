typedef unsigned short u16;
struct Card { unsigned id:13; unsigned rest:19; };
struct Entry { unsigned id:13; unsigned rest:19; u16 f4, f6, f8, fa; int fc; int f10; };
struct Player {
 int life; int pad4; int pad8;
 int handCount, deckCount, graveCount, fieldCount, extraCount;
 int pad20[4];
 struct Entry cards[11];
 char pad10c[0x14];
 struct Card hand[80];
 struct Card deck[80];
 struct Card field[30];
 struct Card grave[80];
 char pad558[0x78];
 struct Card extra[80];
 char pad710[0x158];
};
struct Event { u16 a; u16 kind:4; u16 rest:12; u16 b; u16 c; };
extern struct Player data_ov002_022cf16c[];
extern int data_ov002_022cd73c[];
extern unsigned data_ov002_022cdc78[];
extern int data_ov002_022d016c[];
extern struct Event data_ov002_022d0650[];
extern void func_020aac84(int a0, int a1, ...);
extern int func_020ab054(unsigned char *s1, unsigned char *s2, int n);
extern struct Card func_ov002_021aeb5c(int side, int id);
extern unsigned char data_ov002_022ca880[];
extern unsigned char data_ov002_022ca888[];
extern unsigned char data_ov002_022ca894[];
extern unsigned char data_ov002_022ca8a0[];
extern unsigned char data_ov002_022ca8a4[];
extern unsigned char data_ov002_022ca8ac[];
extern unsigned char data_ov002_022ca8b4[];
extern unsigned char data_ov002_022ca8b8[];
extern unsigned char data_ov002_022ca8c0[];
extern unsigned char data_ov002_022ca8c8[];
extern unsigned char data_ov002_022ca8d0[];
extern unsigned char data_ov002_022ca8dc[];
extern unsigned char data_ov002_022ca8e8[];
extern unsigned char data_ov002_022ca8f4[];
extern unsigned char data_ov002_022ca900[];
extern unsigned char data_ov002_022ca90c[];
extern unsigned char data_ov002_022ca918[];
extern unsigned char data_ov002_022ca920[];
extern unsigned char data_ov002_022ca92c[];
extern unsigned char data_ov002_022ca93c[];
extern unsigned char data_ov002_022ca948[];
extern unsigned char data_ov002_022ca950[];
extern unsigned char data_ov002_022ca95c[];
extern unsigned char data_ov002_022ca968[];
extern unsigned char data_ov002_022ca974[];
extern unsigned char data_ov002_022ca97c[];
int func_ov002_021aec04(char *s) {
 switch (s[0]) {
 case '[':
  if (func_020ab054((unsigned char *)s,data_ov002_022ca880,5)==0) return 1;
  break;
 case 'T':
  if (func_020ab054((unsigned char *)s,data_ov002_022ca888,10)==0) data_ov002_022cd73c[4]=s[11]-'0';
  break;
 case 'P':
  if (func_020ab054((unsigned char *)s,data_ov002_022ca894,8)==0) {
   int side=s[8]-'0'; int n;
   func_020aac84((int)(s+10),(int)data_ov002_022ca8a0,&n);
   data_ov002_022cf16c[side & 1].life=n;
  } else if (func_020ab054((unsigned char *)s,data_ov002_022ca8a4,5)==0) {
   switch(s[6]) {
   case 'D': data_ov002_022d016c[830]=0; data_ov002_022d016c[839]=1; data_ov002_022d016c[840]=1; break;
   case 'S': data_ov002_022d016c[830]=1; data_ov002_022d016c[839]=2; data_ov002_022d016c[840]=1; break;
   case 'M': data_ov002_022d016c[830]=2; data_ov002_022d016c[839]=3; data_ov002_022d016c[840]=1; break;
   case 'B': data_ov002_022d016c[830]=3; data_ov002_022d016c[839]=3; data_ov002_022d016c[840]=22; data_ov002_022d016c[843]=1; break;
   case 'E': data_ov002_022d016c[830]=5; data_ov002_022d016c[839]=4; data_ov002_022d016c[840]=1; break;
   }
  }
  break;
 case 'C':
  if (func_020ab054((unsigned char *)s,data_ov002_022ca8ac,6)==0) {
   switch(s[6]) {
   case 'H': {
    int side=s[10]-'0'; int n;
    if(s[11]!='=') {
     func_020aac84((int)(s+16),(int)data_ov002_022ca8a0,&n);
     data_ov002_022cf16c[side & 1].deck[data_ov002_022cf16c[side & 1].deckCount]=func_ov002_021aeb5c(side,n);
     data_ov002_022cf16c[side & 1].deckCount++;
     data_ov002_022cf16c[side & 1].handCount++;
    } break; }
   case 'D': {
    int side=s[10]-'0'; int n;
    if(s[11]!='=') {
     func_020aac84((int)(s+16),(int)data_ov002_022ca8a0,&n);
     data_ov002_022cf16c[side & 1].deck[data_ov002_022cf16c[side & 1].deckCount]=func_ov002_021aeb5c(side,n);
     data_ov002_022cf16c[side & 1].deckCount++;
    } break; }
   case 'F': {
    int side=s[12]-'0'; int n;
    if(s[13]!='=') {
     func_020aac84((int)(s+18),(int)data_ov002_022ca8a0,&n);
     data_ov002_022cf16c[side & 1].field[data_ov002_022cf16c[side & 1].fieldCount]=func_ov002_021aeb5c(side,n);
     data_ov002_022cf16c[side & 1].fieldCount++;
    } break; }
   case 'E': {
    int side=s[13]-'0'; int n;
    if(s[14]!='=') {
     func_020aac84((int)(s+19),(int)data_ov002_022ca8a0,&n);
     data_ov002_022cf16c[side & 1].extra[data_ov002_022cf16c[side & 1].extraCount]=func_ov002_021aeb5c(side,n);
     data_ov002_022cf16c[side & 1].extraCount++;
    } break; }
   case 'G':
    if(s[7]=='r') {
     int side=s[11]-'0'; int n;
     if(s[12]!='=') {
      func_020aac84((int)(s+17),(int)data_ov002_022ca8a0,&n);
      data_ov002_022cf16c[side & 1].grave[data_ov002_022cf16c[side & 1].graveCount]=func_ov002_021aeb5c(side,n);
      data_ov002_022cf16c[side & 1].graveCount++;
     }
    } else {
     int side=s[10]-'0'; int slot;
     func_020aac84((int)(s+12),(unsigned long)&data_ov002_022ca8a0[0],&slot);
     if(func_020ab054((unsigned char *)(s+15),data_ov002_022ca8b4,1)==0) {
      struct Entry *entry=&data_ov002_022cf16c[side & 1].cards[slot]; int n;
      func_020aac84((int)(s+16),(int)data_ov002_022ca8a0,&n);
      entry->id=n;
     } else if(func_020ab054((unsigned char *)(s+15),data_ov002_022ca8b8,5)==0) {
      struct Entry *entry=&data_ov002_022cf16c[side & 1].cards[slot]; int n;
      func_020aac84((int)(s+21),(int)data_ov002_022ca8a0,&n);
      entry->f8=n;
     } else if(func_020ab054((unsigned char *)(s+15),data_ov002_022ca8c0,5)==0) {
      struct Entry *entry=&data_ov002_022cf16c[side & 1].cards[slot]; int n;
      func_020aac84((int)(s+21),(int)data_ov002_022ca8a0,&n);
      entry->f6=n;
     } else if(func_020ab054((unsigned char *)(s+15),data_ov002_022ca8c8,6)==0) {
      struct Entry *entry=&data_ov002_022cf16c[side & 1].cards[slot]; int n;
      func_020aac84((int)(s+22),(int)data_ov002_022ca8a0,&n);
      entry->fc=n;
     }
    }
    break;
   }
  }
  break;
 case 'E':
  if(func_020ab054((unsigned char *)s,data_ov002_022ca8d0,8)==0) {
   if(s[8]!='=') {
    int n; struct Event *event; unsigned count;
    func_020aac84((int)(s+8),(unsigned long)&data_ov002_022ca8a0[0],&n);
    count=data_ov002_022cdc78[3]; event=&data_ov002_022d0650[n+1];
    if(count <= (unsigned)(n+1)) count=n+1;
    data_ov002_022cdc78[3]=count;
    if(func_020ab054((unsigned char *)(s+12),data_ov002_022ca8dc,9)==0) {
     int n;
     func_020aac84((int)(s+22),(int)data_ov002_022ca8a0,&n);
     event->a=(n & 255) | ((unsigned char)(event->a >> 8) << 8);
    }
    else if(func_020ab054((unsigned char *)(s+12),data_ov002_022ca8e8,9)==0) {
     int n;
     func_020aac84((int)(s+22),(int)data_ov002_022ca8a0,&n);
     event->a=(event->a & 255) | ((unsigned char)n << 8);
    }
    else if(func_020ab054((unsigned char *)(s+12),data_ov002_022ca8f4,9)==0) {
     int n;
     func_020aac84((int)(s+22),(int)data_ov002_022ca8a0,&n);
     event->a=n;
    }
    else if(func_020ab054((unsigned char *)(s+12),data_ov002_022ca900,9)==0) {
     int n;
     func_020aac84((int)(s+22),(int)data_ov002_022ca8a0,&n);
     event->b=(n & 255) | ((unsigned char)(event->b >> 8) << 8);
    }
    else if(func_020ab054((unsigned char *)(s+12),data_ov002_022ca90c,9)==0) {
     int n;
     func_020aac84((int)(s+22),(int)data_ov002_022ca8a0,&n);
     event->b=(event->b & 255) | ((unsigned char)n << 8);
    }
    else if(func_020ab054((unsigned char *)(s+12),data_ov002_022ca918,4)==0) {
     if(func_020ab054((unsigned char *)(s+17),data_ov002_022ca920,10)==0) event->kind=1;
     else if(func_020ab054((unsigned char *)(s+17),data_ov002_022ca92c,12)==0) event->kind=2;
     else if(func_020ab054((unsigned char *)(s+17),data_ov002_022ca93c,8)==0) event->kind=3;
     else if(func_020ab054((unsigned char *)(s+17),data_ov002_022ca948,7)==0) event->kind=5;
     else if(func_020ab054((unsigned char *)(s+17),data_ov002_022ca950,9)==0) event->kind=6;
     else if(func_020ab054((unsigned char *)(s+17),data_ov002_022ca95c,10)==0) event->kind=7;
     else if(func_020ab054((unsigned char *)(s+17),data_ov002_022ca968,9)==0) event->kind=10;
     else if(func_020ab054((unsigned char *)(s+17),data_ov002_022ca974,5)==0) event->kind=11;
     else if(func_020ab054((unsigned char *)(s+17),data_ov002_022ca97c,8)==0) event->kind=13;
    }
   }
  }
  break;
 }
 return 0;
}

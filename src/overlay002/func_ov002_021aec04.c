#include "game/ov002_duel.h"
#include <runtime/string_compare.h>

extern int data_ov002_022cd73c[];
extern unsigned data_ov002_022cdc78[];

extern int sscanf(const char *s, const char *format, ...);
extern Ov002CardWord func_ov002_021aeb5c(int side, int id);
extern unsigned char data_ov002_022ca880[];
extern unsigned char data_ov002_022ca888[];
extern unsigned char data_ov002_022ca894[];
extern char data_ov002_022ca8a0[];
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
  if (strncmp((unsigned char *)s,data_ov002_022ca880,5)==0) return 1;
  break;
 case 'T':
  if (strncmp((unsigned char *)s,data_ov002_022ca888,10)==0) data_ov002_022cd73c[4]=s[11]-'0';
  break;
 case 'P':
  if (strncmp((unsigned char *)s,data_ov002_022ca894,8)==0) {
   int side=s[8]-'0'; int n;
   sscanf(s+10,data_ov002_022ca8a0,&n);
   data_ov002_022cf16c.players[side & 1].lifePoints=n;
  } else if (strncmp((unsigned char *)s,data_ov002_022ca8a4,5)==0) {
   switch(s[6]) {
   case 'D': data_ov002_022cf16c.phase=0; data_ov002_022cf16c.turnStep=1; data_ov002_022cf16c.stepState=1; break;
   case 'S': data_ov002_022cf16c.phase=1; data_ov002_022cf16c.turnStep=2; data_ov002_022cf16c.stepState=1; break;
   case 'M': data_ov002_022cf16c.phase=2; data_ov002_022cf16c.turnStep=3; data_ov002_022cf16c.stepState=1; break;
   case 'B': data_ov002_022cf16c.phase=3; data_ov002_022cf16c.turnStep=3; data_ov002_022cf16c.stepState=22; data_ov002_022cf16c.battleStep=1; break;
   case 'E': data_ov002_022cf16c.phase=5; data_ov002_022cf16c.turnStep=4; data_ov002_022cf16c.stepState=1; break;
   }
  }
  break;
 case 'C':
  if (strncmp((unsigned char *)s,data_ov002_022ca8ac,6)==0) {
   switch(s[6]) {
   case 'H': {
    int side=s[10]-'0'; int n;
    if(s[11]!='=') {
     sscanf(s+16,data_ov002_022ca8a0,&n);
     data_ov002_022cf16c.players[side & 1].deck[data_ov002_022cf16c.players[side & 1].deckCount]=func_ov002_021aeb5c(side,n);
     data_ov002_022cf16c.players[side & 1].deckCount++;
     data_ov002_022cf16c.players[side & 1].handCount++;
    } break; }
   case 'D': {
    int side=s[10]-'0'; int n;
    if(s[11]!='=') {
     sscanf(s+16,data_ov002_022ca8a0,&n);
     data_ov002_022cf16c.players[side & 1].deck[data_ov002_022cf16c.players[side & 1].deckCount]=func_ov002_021aeb5c(side,n);
     data_ov002_022cf16c.players[side & 1].deckCount++;
    } break; }
   case 'F': {
    int side=s[12]-'0'; int n;
    if(s[13]!='=') {
     sscanf(s+18,data_ov002_022ca8a0,&n);
     data_ov002_022cf16c.players[side & 1].extra[data_ov002_022cf16c.players[side & 1].extraCount]=func_ov002_021aeb5c(side,n);
     data_ov002_022cf16c.players[side & 1].extraCount++;
    } break; }
   case 'E': {
    int side=s[13]-'0'; int n;
    if(s[14]!='=') {
     sscanf(s+19,data_ov002_022ca8a0,&n);
     data_ov002_022cf16c.players[side & 1].removed[data_ov002_022cf16c.players[side & 1].removedCount]=func_ov002_021aeb5c(side,n);
     data_ov002_022cf16c.players[side & 1].removedCount++;
    } break; }
   case 'G':
    if(s[7]=='r') {
     int side=s[11]-'0'; int n;
     if(s[12]!='=') {
      sscanf(s+17,data_ov002_022ca8a0,&n);
      data_ov002_022cf16c.players[side & 1].grave[data_ov002_022cf16c.players[side & 1].graveCount]=func_ov002_021aeb5c(side,n);
      data_ov002_022cf16c.players[side & 1].graveCount++;
     }
    } else {
     int side=s[10]-'0'; int slot;
     sscanf(s+12,data_ov002_022ca8a0,&slot);
     if(strncmp((unsigned char *)(s+15),data_ov002_022ca8b4,1)==0) {
      Ov002Slot *entry = &data_ov002_022cf16c.players[side & 1].slots[slot]; int n;
      sscanf(s+16,data_ov002_022ca8a0,&n);
      entry->card.id=n;
     } else if(strncmp((unsigned char *)(s+15),data_ov002_022ca8b8,5)==0) {
      Ov002Slot *entry = &data_ov002_022cf16c.players[side & 1].slots[slot]; int n;
      sscanf(s+21,data_ov002_022ca8a0,&n);
      entry->active=n;
     } else if(strncmp((unsigned char *)(s+15),data_ov002_022ca8c0,5)==0) {
      Ov002Slot *entry = &data_ov002_022cf16c.players[side & 1].slots[slot]; int n;
      sscanf(s+21,data_ov002_022ca8a0,&n);
      entry->value=n;
     } else if(strncmp((unsigned char *)(s+15),data_ov002_022ca8c8,6)==0) {
      Ov002Slot *entry = &data_ov002_022cf16c.players[side & 1].slots[slot]; int n;
      sscanf(s+22,data_ov002_022ca8a0,&n);
      entry->counter=n;
     }
    }
    break;
   }
  }
  break;
 case 'E':
  if(strncmp((unsigned char *)s,data_ov002_022ca8d0,8)==0) {
   if(s[8]!='=') {
    int n; Ov002Node *event; unsigned count;
    sscanf(s+8,data_ov002_022ca8a0,&n);
    count=data_ov002_022cdc78[3]; event=&data_ov002_022cf16c.nodes[n+1];
    if(count <= (unsigned)(n+1)) count=n+1;
    data_ov002_022cdc78[3]=count;
    if(strncmp((unsigned char *)(s+12),data_ov002_022ca8dc,9)==0) {
     int n;
     sscanf(s+22,data_ov002_022ca8a0,&n);
     event->pair=(n & 255) | ((unsigned char)(event->pair >> 8) << 8);
    }
    else if(strncmp((unsigned char *)(s+12),data_ov002_022ca8e8,9)==0) {
     int n;
     sscanf(s+22,data_ov002_022ca8a0,&n);
     event->pair=(event->pair & 255) | ((unsigned char)n << 8);
    }
    else if(strncmp((unsigned char *)(s+12),data_ov002_022ca8f4,9)==0) {
     int n;
     sscanf(s+22,data_ov002_022ca8a0,&n);
     event->pair=n;
    }
    else if(strncmp((unsigned char *)(s+12),data_ov002_022ca900,9)==0) {
     int n;
     sscanf(s+22,data_ov002_022ca8a0,&n);
     event->value=(n & 255) | ((unsigned char)(event->value >> 8) << 8);
    }
    else if(strncmp((unsigned char *)(s+12),data_ov002_022ca90c,9)==0) {
     int n;
     sscanf(s+22,data_ov002_022ca8a0,&n);
     event->value=(event->value & 255) | ((unsigned char)n << 8);
    }
    else if(strncmp((unsigned char *)(s+12),data_ov002_022ca918,4)==0) {
     if(strncmp((unsigned char *)(s+17),data_ov002_022ca920,10)==0) event->kind=1;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca92c,12)==0) event->kind=2;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca93c,8)==0) event->kind=3;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca948,7)==0) event->kind=5;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca950,9)==0) event->kind=6;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca95c,10)==0) event->kind=7;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca968,9)==0) event->kind=10;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca974,5)==0) event->kind=11;
     else if(strncmp((unsigned char *)(s+17),data_ov002_022ca97c,8)==0) event->kind=13;
    }
   }
  }
  break;
 }
 return 0;
}
